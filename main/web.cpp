// The web server: gives out the page and passes /api requests to the core's thread.
#include <cstring>
#include <memory>
#include "app.h"
#include "esp_http_server.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "lwip/sockets.h"

using namespace kopplo;

extern const uint8_t page_start[] asm("_binary_index_html_gz_start");
extern const uint8_t page_end[] asm("_binary_index_html_gz_end");
static Core *core;
static Api *api;

static esp_err_t page(httpd_req_t *r) {
  httpd_resp_set_type(r, "text/html; charset=utf-8");
  httpd_resp_set_hdr(r, "Content-Encoding", "gzip");
  httpd_resp_set_hdr(r, "Cache-Control", "no-cache");
  httpd_resp_set_hdr(r, "X-Frame-Options", "DENY");
  return httpd_resp_send(r, (const char *) page_start, page_end - page_start);
}

// Both ends of the connection must be on the setup network (192.168.4.x).
static bool from_setup_network(httpd_req_t *r) {
  int fd = httpd_req_to_sockfd(r);
  auto on_setup = [](const sockaddr_storage &a) {
    uint32_t ip = a.ss_family == AF_INET ? ((const sockaddr_in *) &a)->sin_addr.s_addr : ((const sockaddr_in6 *) &a)->sin6_addr.un.u32_addr[3];
    return (ntohl(ip) >> 8) == 0xC0A804;
  };
  sockaddr_storage here = {}, there = {};
  socklen_t n = sizeof(here), m = sizeof(there);
  return getsockname(fd, (sockaddr *) &here, &n) == 0 && getpeername(fd, (sockaddr *) &there, &m) == 0 && on_setup(here) && on_setup(there);
}

static esp_err_t api_call(httpd_req_t *r) {
  if (r->content_len > MAX_PACKAGE_BYTES) return httpd_resp_send_err(r, HTTPD_413_CONTENT_TOO_LARGE, "too large");
  auto q = std::make_shared<ApiRequest>();
  q->method = http_method_str((http_method) r->method);
  q->path = r->uri;
  q->setup_network = from_setup_network(r);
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
  core->post([q, w]() { w->res = api->handle(*q); xSemaphoreGive(w->done); });
  if (xSemaphoreTake(w->done, pdMS_TO_TICKS(15000)) != pdTRUE) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "busy");

  const ApiResponse &a = w->res;
  const char *status = a.status == 200 ? "200 OK" : a.status == 400 ? "400 Bad Request" : a.status == 401 ? "401 Unauthorized" : a.status == 403 ? "403 Forbidden" :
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
  cfg.uri_match_fn = httpd_uri_match_wildcard;
  cfg.stack_size = 6144;
  cfg.lru_purge_enable = true;
  httpd_handle_t h;
  ESP_ERROR_CHECK(httpd_start(&h, &cfg));
  for (httpd_method_t m : {HTTP_GET, HTTP_POST, HTTP_PUT, HTTP_DELETE}) {
    httpd_uri_t u = {};
    u.uri = "/api/*";
    u.method = m;
    u.handler = api_call;
    httpd_register_uri_handler(h, &u);
  }
  httpd_uri_t u = {};
  u.uri = "/*";
  u.method = HTTP_GET;
  u.handler = page;
  httpd_register_uri_handler(h, &u);
}
