// The web server: gives out the page and passes /api requests to the core's thread.
#include <cstring>
#include <memory>
#include "app.h"
#include "esp_timer.h"
#include "esp_app_desc.h"
#include "esp_http_server.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "lwip/sockets.h"
#include "miniz.h"

using namespace kopplo;

extern const uint8_t page_start[] asm("_binary_index_html_gz_start");
extern const uint8_t page_end[] asm("_binary_index_html_gz_end");
extern const uint8_t packages_start[] asm("_binary_packages_bin_start");
extern const uint8_t packages_end[] asm("_binary_packages_bin_end");
static Core *core;
static Api *api;

static std::string header(httpd_req_t *r, const char *name) {
  char b[160];
  return httpd_req_get_hdr_value_str(r, name, b, sizeof(b)) == ESP_OK ? b : "";
}
static bool in_setup_range(const sockaddr_storage &a) {   // 192.168.4.x
  uint32_t ip = a.ss_family == AF_INET ? ((const sockaddr_in *) &a)->sin_addr.s_addr : ((const sockaddr_in6 *) &a)->sin6_addr.un.u32_addr[3];
  return (ntohl(ip) >> 8) == 0xC0A804;
}
// Is the visitor on the setup network? From there the hub also answers on its home address.
static bool on_setup_network(httpd_req_t *r) {
  sockaddr_storage there = {};
  socklen_t n = sizeof(there);
  return getpeername(httpd_req_to_sockfd(r), (sockaddr *) &there, &n) == 0 && in_setup_range(there);
}
// The same, and it used the setup address: both ends must match.
static bool from_setup_network(httpd_req_t *r) {
  sockaddr_storage here = {};
  socklen_t n = sizeof(here);
  return on_setup_network(r) && getsockname(httpd_req_to_sockfd(r), (sockaddr *) &here, &n) == 0 && in_setup_range(here);
}

static std::string visitor(httpd_req_t *r) {
  sockaddr_storage there = {};
  socklen_t n = sizeof(there);
  char b[INET6_ADDRSTRLEN] = "";
  if (getpeername(httpd_req_to_sockfd(r), (sockaddr *) &there, &n) != 0) return "";
  const bool six = there.ss_family == AF_INET6;
  inet_ntop(there.ss_family, six ? (const void *) &((const sockaddr_in6 *) &there)->sin6_addr : (const void *) &((const sockaddr_in *) &there)->sin_addr, b, sizeof(b));
  return b;
}

// The page and the list only change with the firmware: the browser keeps them and asks if they still hold.
static bool unchanged(httpd_req_t *r) {
  static char tag[20];
  if (!tag[0]) { char sha[17]; esp_app_get_elf_sha256(sha, sizeof(sha)); snprintf(tag, sizeof(tag), "\"%s\"", sha); }
  httpd_resp_set_hdr(r, "ETag", tag);
  httpd_resp_set_hdr(r, "Cache-Control", "no-cache");
  if (header(r, "If-None-Match") != tag) return false;
  httpd_resp_set_status(r, "304 Not Modified");
  httpd_resp_send(r, nullptr, 0);
  return true;
}

// The packages that came with the firmware, see one_file() in tools/pack.py: "index", and a part for each category.
struct Part { const uint8_t *at{nullptr}; size_t size{0}, unpacked{0}; };
static Part part(const std::string &name) {
  const char *all = (const char *) packages_start, *head = (const char *) memmem(all, packages_end - packages_start, "\n\n", 2);
  Part p;
  for (const char *line = all; head && line < head; line = strchr(line, '\n') + 1) {
    char n[32];
    unsigned at, size, unpacked;
    if (sscanf(line, "%31s %u %u %u", n, &at, &size, &unpacked) == 4 && name == n) p = {(const uint8_t *) head + 2 + at, size, unpacked};
  }
  return p;
}
static esp_err_t packages(httpd_req_t *r) {
  // /packages.json, or /packages/<category>.json
  std::string name = r->uri;
  name = name.rfind("/packages/", 0) == 0 && name.size() > 15 ? name.substr(10, name.size() - 15) : "index";
  const Part p = part(name);
  if (!p.at) return httpd_resp_send_404(r);
  if (unchanged(r)) return ESP_OK;
  httpd_resp_set_type(r, "application/json");
  httpd_resp_set_hdr(r, "Content-Encoding", "gzip");
  return httpd_resp_send(r, (const char *) p.at, p.size);
}

// For the hub's own screen, which has no browser to unpack it. The chip's ROM can do it.
std::string shipped_packages(const std::string &name) {
  const Part p = part(name);
  if (!p.at) return "";
  // What pack.py writes: ten bytes, the packed text, then a checksum and the text's length.
  size_t in = p.size - 18, n = p.unpacked;
  std::string out(n, 0);
  auto state = std::make_unique<tinfl_decompressor>();
  tinfl_init(state.get());
  auto *to = (uint8_t *) out.data();
  if (tinfl_decompress(state.get(), p.at + 10, &in, to, to, &n, TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF) != TINFL_STATUS_DONE) out.clear();
  return out;
}

// The setup page asks for this at the hub's new address, to know when the phone is back on the home
// network. It is the only thing another origin may read, and it says nothing else.
static esp_err_t hello(httpd_req_t *r) {
  httpd_resp_set_type(r, "application/json");
  httpd_resp_set_hdr(r, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_hdr(r, "Cache-Control", "no-store");
  return httpd_resp_sendstr(r, on_setup_network(r) ? "{\"kopplo\":true,\"home\":false}" : "{\"kopplo\":true,\"home\":true}");
}

static esp_err_t page(httpd_req_t *r) {
  // Phones test a new Wi-Fi by opening a known address. Sent on to the hub, they show the page by themselves.
  if (from_setup_network(r) && header(r, "Host").rfind("192.168.4.1", 0) != 0) {
    httpd_resp_set_status(r, "302 Found");
    httpd_resp_set_hdr(r, "Location", "http://192.168.4.1/");
    httpd_resp_set_hdr(r, "Cache-Control", "no-store");
    return httpd_resp_sendstr(r, "Kopplo OS");
  }
  if (unchanged(r)) return ESP_OK;
  httpd_resp_set_type(r, "text/html; charset=utf-8");
  httpd_resp_set_hdr(r, "Content-Encoding", "gzip");
  httpd_resp_set_hdr(r, "X-Frame-Options", "DENY");
  return httpd_resp_send(r, (const char *) page_start, page_end - page_start);
}


static esp_err_t api_call(httpd_req_t *r) {
  if (r->content_len > MAX_PACKAGE_BYTES) return httpd_resp_send_err(r, HTTPD_413_CONTENT_TOO_LARGE, "too large");
  auto q = std::make_shared<ApiRequest>();
  q->method = http_method_str((http_method) r->method);
  q->path = r->uri;
  q->setup_network = from_setup_network(r);
  q->address = visitor(r);
  q->host = header(r, "Host");
  q->origin = header(r, "Origin");
  if (q->path == "/mcp") {
    q->authorization = header(r, "Authorization");
    q->mcp_version = header(r, "MCP-Protocol-Version");
    q->mcp_method = header(r, "Mcp-Method");
    q->mcp_name = header(r, "Mcp-Name");
  }
  char token[65];
  size_t n = sizeof(token);
  if (httpd_req_get_cookie_val(r, "kopplo", token, &n) == ESP_OK) q->token = token;
  q->body.resize(r->content_len);
  for (size_t got = 0; got < q->body.size();) {
    int k = httpd_req_recv(r, &q->body[got], q->body.size() - got);
    if (k <= 0) return ESP_FAIL;
    got += k;
  }
  struct Wait { ApiResponse res; SemaphoreHandle_t done = xSemaphoreCreateBinary(); ~Wait() { vSemaphoreDelete(done); } };
  auto w = std::make_shared<Wait>();
  core->post([q, w]() {
    const int64_t from = esp_timer_get_time();
    w->res = api->handle(*q);
    xSemaphoreGive(w->done);
    // Everything else waits meanwhile, so it is worth knowing. Only which kind of question: the rest of an address may be private.
    if (const int ms = (int) ((esp_timer_get_time() - from) / 1000); ms > 300) core->log('I', "hub", q->method + " " + (q->path.compare(0, 5, "/api/") == 0 ? q->path.substr(0, q->path.find_first_of("/?", 5)) : "a question") + " took " + std::to_string(ms) + " ms");
  });
  if (xSemaphoreTake(w->done, pdMS_TO_TICKS(15000)) != pdTRUE) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "busy");

  const ApiResponse &a = w->res;
  const char *status = a.status == 200 ? "200 OK" : a.status == 202 ? "202 Accepted" : a.status == 405 ? "405 Method Not Allowed" : a.status == 400 ? "400 Bad Request" : a.status == 401 ? "401 Unauthorized" : a.status == 403 ? "403 Forbidden" :
                       a.status == 404 ? "404 Not Found" : a.status == 429 ? "429 Too Many Requests" : "500 Internal Server Error";
  httpd_resp_set_status(r, status);
  httpd_resp_set_type(r, "application/json");
  httpd_resp_set_hdr(r, "Cache-Control", "no-store");
  std::string cookie;
  if (!a.new_token.empty()) cookie = "kopplo=" + a.new_token + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=31536000";
  if (a.clear_token) cookie = "kopplo=; Path=/; HttpOnly; SameSite=Strict; Max-Age=0";
  if (!cookie.empty()) httpd_resp_set_hdr(r, "Set-Cookie", cookie.c_str());
  return httpd_resp_send(r, a.body.data(), a.body.size());
}

void web_start(Core &c, Api &a) {
  core = &c;
  api = &a;
  httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
  cfg.max_uri_handlers = 12;
  cfg.uri_match_fn = httpd_uri_match_wildcard;
  cfg.stack_size = 6144;
  cfg.lru_purge_enable = true;
  httpd_handle_t h;
  ESP_ERROR_CHECK(httpd_start(&h, &cfg));
  auto get = [h](const char *uri, esp_err_t (*fn)(httpd_req_t *)) {
    httpd_uri_t u = {};
    u.uri = uri;
    u.method = HTTP_GET;
    u.handler = fn;
    httpd_register_uri_handler(h, &u);
  };
  get("/api/hello", hello);
  get("/packages.json", packages);
  get("/packages/*", packages);
  for (httpd_method_t m : {HTTP_GET, HTTP_POST, HTTP_PUT, HTTP_DELETE}) {
    httpd_uri_t u = {};
    u.uri = "/api/*";
    u.method = m;
    u.handler = api_call;
    httpd_register_uri_handler(h, &u);
    if (m == HTTP_PUT) continue;
    u.uri = "/mcp";                                    // for the owner's AI, with a key
    httpd_register_uri_handler(h, &u);
  }
  get("/*", page);
}
