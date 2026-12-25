#include "kopplo/history.h"
#include <ArduinoJson.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <set>
#include "kopplo/core.h"

namespace kopplo {

constexpr int32_t History::KEEP[];
static constexpr int32_t STEP[3] = {300, 3600, 86400};
static constexpr size_t HEAD = 12, CELL = 14, MAX_FILE = 6 * 1024 * 1024;
static constexpr size_t LARGE = 2048 / sizeof(HistoryCell) + 1;     // cells: from this size on they are kept in the external RAM
static constexpr size_t WAITING = 48;                  // records kept while the card is out: about four hours

// ---------------------------------------------------------------- time
// A day is one of the home's own days, also when the clocks change. It is counted from 1970.
static int32_t day_number(int y, int m, int d) {
  y -= m <= 2;
  int era = (y >= 0 ? y : y - 399) / 400, yoe = y - era * 400, doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  return era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
}
static tm day_of(int32_t n) {                          // noon, so that adding and subtracting days is safe
  tm t = {};
  t.tm_year = 70; t.tm_mday = 1 + n; t.tm_hour = 12; t.tm_isdst = -1;
  mktime(&t);
  return t;
}
static int32_t slot_of(int level, int64_t now) {
  if (level < 2) return (int32_t) (now / STEP[level]);
  time_t t = (time_t) now;
  tm l;
  localtime_r(&t, &l);
  return day_number(l.tm_year + 1900, l.tm_mon + 1, l.tm_mday);
}
static int64_t start_of(int level, int32_t slot) {
  if (level < 2) return (int64_t) slot * STEP[level];
  tm t = day_of(slot);
  t.tm_hour = 0; t.tm_isdst = -1;
  return mktime(&t);
}

// ---------------------------------------------------------------- files
static uint32_t crc32(const uint8_t *p, size_t n) {
  uint32_t c = ~0u;
  while (n--) { c ^= *p++; for (int k = 0; k < 8; k++) c = c & 1 ? c >> 1 ^ 0xEDB88320u : c >> 1; }
  return ~c;
}
static uint64_t size_of(const std::string &path) { struct stat s; return stat(path.c_str(), &s) == 0 ? (uint64_t) s.st_size : 0; }

std::string HistoryFiles::file_of(int level, int32_t slot) {
  tm l;
  if (level < 2) { time_t t = (time_t) slot * STEP[level]; localtime_r(&t, &l); } else l = day_of(slot);
  char b[24];
  strftime(b, sizeof(b), level < 2 ? "%Y%m%d.BIN" : "%Y.BIN", &l);
  return b;
}

std::vector<std::string> HistoryFiles::list(int level) const {
  std::vector<std::string> out;
  if (DIR *d = opendir(dir_(level).c_str())) {
    while (dirent *e = readdir(d)) if (strlen(e->d_name) > 4 && isdigit((unsigned char) e->d_name[0])) out.push_back(e->d_name);
    closedir(d);
  }
  std::sort(out.begin(), out.end());
  return out;
}

bool HistoryFiles::open(std::string &err) {
  mkdir(root_.c_str(), 0755);
  used_ = 0;
  for (int l = 0; l < 3; l++) {
    mkdir(dir_(l).c_str(), 0755);
    for (const std::string &f : list(l)) used_ += size_of(dir_(l) + "/" + f);
  }
  struct stat s;
  if (stat(dir_(2).c_str(), &s) != 0) { err = strerror(errno); return false; }
  names_.clear();
  places_.clear();
  std::string text;
  read_file(root_ + "/NAMES.TXT", text, 1024 * 1024);
  for (size_t a = 0; a < text.size();) {
    size_t b = text.find('\n', a);
    std::string line = text.substr(a, b == std::string::npos ? b : b - a);
    a = b == std::string::npos ? text.size() : b + 1;
    size_t t1 = line.find('\t'), t2 = t1 == std::string::npos ? t1 : line.find('\t', t1 + 1);
    HistoryName n{line.substr(0, t1), t2 == std::string::npos ? "" : line.substr(t1 + 1, t2 - t1 - 1), t2 != std::string::npos && line.compare(t2 + 1, 5, "meter") == 0};
    places_[n.id] = (uint16_t) names_.size();
    names_.push_back(n);
  }
  // The power went while a name was written: the next one must not end up on the same line.
  if (!text.empty() && text.back() != '\n') if (FILE *f = fopen((root_ + "/NAMES.TXT").c_str(), "ab")) { fputc('\n', f); fclose(f); }
  return true;
}

static bool append(const std::string &path, const std::string &data, std::string &err) {
  FILE *f = fopen(path.c_str(), "ab");
  bool ok = f && fwrite(data.data(), 1, data.size(), f) == data.size();
  int e = ok ? 0 : errno;
  if (f && fclose(f) != 0 && ok) { ok = false; e = errno; }
  if (!ok) { errno = e; err = strerror(e); }
  return ok;
}

bool HistoryFiles::drop_oldest_() {
  for (int l = 0; l < 2; l++) {
    std::vector<std::string> all = list(l);
    if (all.size() < 2) continue;
    std::string path = dir_(l) + "/" + all[0];
    uint64_t n = size_of(path);
    if (unlink(path.c_str()) != 0) return false;
    used_ -= std::min(used_, n);
    return true;
  }
  return false;
}

bool HistoryFiles::add(const HistoryRecord &r, const std::vector<HistoryName> &names, std::string &err) {
  std::string more;
  size_t had = names_.size();
  std::string b(HEAD, 0);
  b.reserve(HEAD + r.cells.size() * CELL);
  uint16_t count = 0;
  for (const HistoryCell &c : r.cells) {
    if (c.name >= names.size()) continue;
    const HistoryName &n = names[c.name];
    auto it = places_.find(n.id);
    // A value that has become something else, such as another unit, begins again under a new number.
    if (it == places_.end() || names_[it->second].unit != n.unit || names_[it->second].meter != n.meter) {
      if (names_.size() >= 65535) continue;
      places_[n.id] = (uint16_t) names_.size();
      names_.push_back(n);
      more += n.id + "\t" + n.unit + "\t" + (n.meter ? "meter" : "") + "\n";
      it = places_.find(n.id);
    }
    char cell[CELL];
    memcpy(cell, &it->second, 2);
    memcpy(cell + 2, c.v, 12);
    b.append(cell, CELL);
    count++;
  }
  b[0] = 'K'; b[1] = 'H';
  memcpy(&b[2], &count, 2);
  memcpy(&b[4], &r.slot, 4);
  uint32_t sum = crc32((const uint8_t *) &b[2], 6) ^ crc32((const uint8_t *) b.data() + HEAD, b.size() - HEAD);
  memcpy(&b[8], &sum, 4);

  auto forget = [&] { while (names_.size() > had) { places_.erase(names_.back().id); names_.pop_back(); } };
  while (limit_ && used_ + b.size() > limit_ && drop_oldest_()) {}
  if (!more.empty() && !append(root_ + "/NAMES.TXT", more, err)) { forget(); return false; }
  std::string path = dir_(r.level) + "/" + file_of(r.level, r.slot);
  if (!append(path, b, err)) {
    if (errno != ENOSPC || !drop_oldest_() || !append(path, b, err)) return false;
  }
  used_ += b.size();
  return true;
}

std::vector<HistoryRecord> HistoryFiles::read(int level, const std::string &file, const NameOf &name_of) {
  std::vector<HistoryRecord> out;
  std::string d;
  if (!read_file(dir_(level) + "/" + file, d, MAX_FILE)) return out;
  std::vector<int> to(names_.size(), -2);
  for (size_t i = 0; i + HEAD <= d.size();) {
    uint16_t count;
    int32_t slot;
    uint32_t sum;
    memcpy(&count, &d[i + 2], 2);
    memcpy(&slot, &d[i + 4], 4);
    memcpy(&sum, &d[i + 8], 4);
    size_t n = (size_t) count * CELL;
    if (d[i] != 'K' || d[i + 1] != 'H' || i + HEAD + n > d.size() ||
        sum != (crc32((const uint8_t *) &d[i + 2], 6) ^ crc32((const uint8_t *) d.data() + i + HEAD, n))) { i++; continue; }     // half of one: look for the next
    HistoryRecord r{level, slot, {}};
    r.cells.reserve(std::max<size_t>(count, LARGE));
    for (size_t p = i + HEAD; p < i + HEAD + n; p += CELL) {
      HistoryCell c;
      memcpy(&c.name, &d[p], 2);
      memcpy(c.v, &d[p + 2], 12);
      if (c.name >= names_.size()) continue;
      if (to[c.name] == -2) to[c.name] = places_[names_[c.name].id] == c.name ? name_of(names_[c.name]) : -1;
      if (to[c.name] < 0) continue;
      c.name = (uint16_t) to[c.name];
      r.cells.push_back(c);
    }
    out.push_back(std::move(r));
    i += HEAD + n;
  }
  return out;
}

// ---------------------------------------------------------------- in memory, on the core's thread
static size_t offset(int level) { return level == 0 ? 0 : level == 1 ? History::KEEP[0] : History::KEEP[0] + History::KEEP[1]; }

History::~History() { for (auto &s : series_) core_.platform().big_free(s.second.ring); }

bool History::wanted(const Entity &e) {
  if (e.type == "button" || e.type == "text" || e.type == "select" || e.device_class == "timestamp") return false;
  return e.value.type == ValueType::Number || e.value.type == ValueType::Bool;
}
static bool is_meter(const Entity &e) { return e.type == "sensor" && (e.device_class == "energy" || e.device_class == "gas" || e.device_class == "water"); }

float *History::cell_(const Series &s, int level, int32_t slot) const { return s.ring + (offset(level) + slot % KEEP[level]) * 3; }

History::Series *History::series_of_(const std::string &id, const std::string &unit, bool meter) {
  auto it = series_.find(id);
  if (it == series_.end()) {
    if (series_.size() >= MAX) {                       // the room goes to values that exist
      for (it = series_.begin(); it != series_.end() && core_.entities().find(it->first); ++it) {}
      if (it == series_.end() || !core_.entities().find(id)) return nullptr;
      core_.platform().big_free(it->second.ring);
      series_.erase(it);
    }
    size_t n = (offset(2) + KEEP[2]) * 3;
    if (core_.platform().big_free_bytes() < Core::MEMORY_RESERVE) return nullptr;
    float *ring = (float *) core_.platform().big_realloc(nullptr, n * sizeof(float));
    if (!ring) return nullptr;
    std::fill(ring, ring + n, NAN);
    it = series_.emplace(id, Series{}).first;
    it->second.ring = ring;
    it->second.meter = meter;
    it->second.before = NAN;
    std::lock_guard<std::mutex> l(mu_);
    auto p = places_.find(id);
    if (p == places_.end()) { p = places_.emplace(id, (uint16_t) names_.size()).first; names_.push_back({id, unit, meter}); }
    it->second.name = p->second;
  }
  return &it->second;
}

void History::begin_(int64_t now) { for (int l = 0; l < LEVELS; l++) at_[l] = slot_of(l, now); }

uint32_t History::loop() {
  int64_t now = core_.platform().now();
  if (now <= 0) return 5000;
  int64_t since = now - sampled_;
  if (since >= 0 && since < SAMPLE_S) return (uint32_t) (SAMPLE_S - since) * 1000;
  sampled_ = now;
  if (!at_[0]) begin_(now);
  if (slot_of(0, now) < at_[0] - 12) {                 // the clock was far ahead: what was written then is wrong
    for (auto &s : series_) { std::fill(s.second.ring, s.second.ring + (offset(2) + KEEP[2]) * 3, NAN); s.second.n = 0; s.second.before = NAN; }
    begin_(now);
  }
  for (int l = 0; l < LEVELS; l++) { int32_t s = slot_of(l, now); if (s > at_[l]) close_(l, s); }
  sample_(now);
  return SAMPLE_S * 1000;
}

void History::sample_(int64_t) {
  for (auto &kv : core_.entities().all()) {
    const Entity &e = kv.second;
    if (!wanted(e) || !std::isfinite(e.value.num)) continue;
    bool meter = is_meter(e);
    Series *s = series_of_(e.id, e.unit, meter);
    if (!s) continue;
    if (!s->seen) {
      s->seen = true;
      std::lock_guard<std::mutex> l(mu_);
      if (s->meter != meter || names_[s->name].unit != e.unit) {     // after an update of its package it is something else
        s->meter = names_[s->name].meter = meter;
        names_[s->name].unit = e.unit;
        std::fill(s->ring, s->ring + (offset(2) + KEEP[2]) * 3, NAN);
        s->before = NAN;
      }
    }
    float v = (float) e.value.num;
    s->min = s->n ? std::min(s->min, v) : v;
    s->max = s->n ? std::max(s->max, v) : v;
    s->sum += v;
    s->last = v;
    s->n++;
  }
}

// What a meter used since it was read before. One that says less has begun again from zero, unless it
// is so little less that it only corrects itself.
static float used_since(float before, float now) {
  if (std::isnan(before)) return 0;
  if (now >= before) return now - before;
  return now < before * .9f ? std::max(0.f, now) : 0;
}

bool History::gather_(const Series &s, int level, int32_t slot, float v[3]) const {
  if (level == 0) {
    if (slot != at_[0] || !s.n) return false;
    if (s.meter) { v[0] = s.last; v[1] = used_since(s.before, s.last); v[2] = 0; }
    else { v[0] = (float) (s.sum / s.n); v[1] = s.min; v[2] = s.max; }
    return true;
  }
  int32_t from = slot_of(level - 1, start_of(level, slot)), to = slot_of(level - 1, start_of(level, slot + 1) - 1);
  from = std::max(from, at_[level - 1] - KEEP[level - 1] + 1);
  to = std::min(to, at_[level - 1]);
  double sum = 0;
  int n = 0;
  for (int32_t i = from; i <= to; i++) {
    float x[3];
    if (!read_(s, level - 1, i, x)) continue;
    if (s.meter) { v[0] = x[0]; v[1] = (n ? v[1] : 0) + x[1]; v[2] = 0; }
    else { sum += x[0]; v[1] = n ? std::min(v[1], x[1]) : x[1]; v[2] = n ? std::max(v[2], x[2]) : x[2]; }
    n++;
  }
  if (n && !s.meter) v[0] = (float) (sum / n);
  return n > 0;
}

bool History::read_(const Series &s, int level, int32_t slot, float v[3]) const {
  if (slot > at_[level] || slot <= at_[level] - KEEP[level]) return false;
  if (slot == at_[level]) return gather_(s, level, slot, v);
  const float *c = cell_(s, level, slot);
  if (std::isnan(c[0])) return false;
  memcpy(v, c, 12);
  return true;
}

void History::send_(HistoryRecord r) {
  if (r.cells.empty()) return;
  auto p = std::make_shared<const HistoryRecord>(std::move(r));
  std::lock_guard<std::mutex> l(mu_);
  if (p->level > 0) { for_own_.push_back(p); if (for_own_.size() > WAITING) for_own_.pop_front(); }
  if (had_card_) { for_card_.push_back(p); if (for_card_.size() > WAITING) for_card_.pop_front(); }
}

// The time of a slot is over: write it down and go on with the slot `next`. Level 0 comes first, so
// that the hour finds its last five minutes, and the day its last hour.
void History::close_(int level, int32_t next) {
  HistoryRecord r{level, at_[level], {}};
  r.cells.reserve(std::max(series_.size(), LARGE));
  for (auto &kv : series_) {
    Series &s = kv.second;
    if (s.meter && level == 0 && s.n && std::isnan(s.before)) {      // since a restart: what was it before that?
      for (int l = 0; l < LEVELS && std::isnan(s.before); l++)
        for (int32_t i = at_[l] - 1; i > at_[l] - KEEP[l] && std::isnan(s.before); i--) s.before = cell_(s, l, i)[0];
    }
    HistoryCell c;
    c.name = s.name;
    if (!gather_(s, level, at_[level], c.v)) c.v[0] = c.v[1] = c.v[2] = NAN; else r.cells.push_back(c);
    memcpy(cell_(s, level, at_[level]), c.v, 12);
    for (int32_t i = std::max(at_[level] + 1, next - KEEP[level]); i <= next; i++) { float *x = cell_(s, level, i); x[0] = x[1] = x[2] = NAN; }
    if (level == 0) { if (s.n) s.before = s.last; s.n = 0; s.sum = 0; }
  }
  at_[level] = next;
  send_(std::move(r));
}

void History::fill_(const std::vector<HistoryRecord> &records) {
  if (!at_[0]) begin_(core_.platform().now());
  std::vector<HistoryName> names;
  { std::lock_guard<std::mutex> l(mu_); names = names_; }
  std::vector<Series *> known(names.size(), nullptr);
  std::vector<bool> asked(names.size(), false);
  for (const HistoryRecord &r : records) {
    if (r.slot >= at_[r.level] || r.slot <= at_[r.level] - KEEP[r.level]) continue;
    for (const HistoryCell &c : r.cells) {
      if (!asked[c.name]) { asked[c.name] = true; known[c.name] = series_of_(names[c.name].id, names[c.name].unit, names[c.name].meter); }
      Series *s = known[c.name];
      if (!s || s->meter != names[c.name].meter) continue;
      float *x = cell_(*s, r.level, r.slot);
      if (std::isnan(x[0])) memcpy(x, c.v, 12);
    }
  }
}

// The hub was off when an hour or a day ended: work it out from what was written before that.
void History::mend_() {
  for (int l = 1; l < LEVELS; l++) {
    int32_t first = slot_of(l, start_of(l - 1, at_[l - 1] - KEEP[l - 1] + 1)) + 1;
    for (int32_t i = first; i < at_[l]; i++) {
      HistoryRecord r{l, i, {}};
      for (auto &kv : series_) {
        HistoryCell c;
        c.name = kv.second.name;
        float *x = cell_(kv.second, l, i);
        if (!std::isnan(x[0]) || !gather_(kv.second, l, i, c.v)) continue;
        memcpy(x, c.v, 12);
        r.cells.push_back(c);
      }
      send_(std::move(r));
    }
  }
}

// ---------------------------------------------------------------- answers
bool History::line(const std::string &id, const std::string &span, int back, Line &out) {
  auto it = series_.find(id);
  const Entity *e = core_.entities().find(id);
  int days = span == "day" ? 1 : span == "week" ? 7 : span == "month" ? 30 : span == "year" ? 365 : 0;
  if (!days || back < 0 || back > 400) return false;
  out = Line{};
  out.meter = it != series_.end() ? it->second.meter : e && is_meter(*e);
  out.yes_no = e && (e->value.type == ValueType::Bool || e->type == "binary_sensor" || e->type == "switch");
  // Five minutes for the last two days, hours for five weeks, and days for the rest.
  int level = days == 365 ? 2 : out.meter ? (days == 1 ? 1 : 2) : days == 1 && back < 2 ? 0 : 1;
  if (level == 1 && days * (back + 1) > KEEP[1] / 24) level = 2;
  out.step = level < 2 ? STEP[level] : 0;
  int64_t now = core_.platform().now();
  if (now <= 0) return true;
  if (!at_[0]) begin_(now);
  int32_t n = level == 2 ? days : days * 86400 / STEP[level], last = at_[level] - back * n;
  if (level == 2 && days == 1) n = 1;
  // Without a card the hub has only the hours of the time before it started. An hour of which there are no
  // five minutes at all is shown by its mean.
  int32_t hour = -1;
  float whole[3];
  bool only_hour = false;
  for (int32_t i = last - n + 1; i <= last; i++) {
    float v[3];
    bool ok = it != series_.end() && read_(it->second, level, i, v);
    if (level == 0 && it != series_.end() && i / 12 != hour) {
      hour = i / 12;
      only_hour = hour < at_[1] && read_(it->second, 1, hour, whole);
      for (int32_t k = hour * 12; only_hour && k < hour * 12 + 12; k++) if (float x[3]; read_(it->second, 0, k, x)) only_hour = false;
    }
    if (level == 0 && !ok && only_hour) { ok = true; memcpy(v, whole, 12); }
    out.at.push_back(start_of(level, i));
    out.mean.push_back(!ok ? NAN : out.meter ? v[1] : v[0]);
    if (out.meter) continue;
    out.min.push_back(ok ? v[1] : NAN);
    out.max.push_back(ok ? v[2] : NAN);
  }
  out.end = start_of(level, last + 1);
  return true;
}

std::vector<History::Cell> History::cells(const std::string &id, int level, int64_t from, int64_t to) {
  std::vector<Cell> out;
  auto it = series_.find(id);
  const int64_t now = core_.platform().now();
  if (it == series_.end() || now <= 0 || level < 1 || level >= LEVELS) return out;
  if (!at_[0]) begin_(now);
  const int32_t oldest = at_[level] - KEEP[level] + 1, newest = std::min(at_[level], slot_of(level, to - 1));
  for (int32_t i = std::max(oldest, slot_of(level, from)); i <= newest; i++) {
    float v[3];
    if (start_of(level, i) < from || !read_(it->second, level, i, v)) continue;
    out.push_back({start_of(level, i), it->second.meter ? NAN : v[0], it->second.meter ? v[1] : NAN});
  }
  return out;
}

static void add_number(std::string &s, float v) {
  char b[24];
  if (std::isfinite(v)) snprintf(b, sizeof(b), std::fabs(v) >= 10000 ? "%.0f" : "%.4g", (double) v);
  s += std::isfinite(v) ? b : "null";
}

bool History::json(const std::vector<std::string> &ids, const std::string &span, int back, std::string &out, std::string &err) {
  out = "{\"series\":[";
  size_t n = 0;
  for (const std::string &id : ids) {
    if (++n > 24) { err = "At most 24 values at a time"; return false; }
    Entity *e = core_.entities().find(id);
    if (!e) continue;
    Line l;
    if (!line(id, span, back, l)) { err = "The span is day, week, month or year"; return false; }
    if (out.back() == '}') out += ",";
    out += "{\"id\":\"" + e->id + "\",\"meter\":" + (l.meter ? "true" : "false") + ",\"yes_no\":" + (l.yes_no ? "true" : "false") + ",\"end\":" + std::to_string(l.end) + ",\"step\":" + std::to_string(l.step) + ",\"at\":[";
    for (size_t i = 0; i < (l.step ? std::min<size_t>(1, l.at.size()) : l.at.size()); i++) out += (i ? "," : "") + std::to_string(l.at[i]);
    auto add = [&](const char *name, const std::vector<float> &v) {
      out += std::string("],\"") + name + "\":[";
      for (size_t i = 0; i < v.size(); i++) { if (i) out += ","; add_number(out, v[i]); }
    };
    add(l.meter ? "used" : "mean", l.mean);
    if (!l.meter && !l.yes_no) { add("min", l.min); add("max", l.max); }
    out += "]}";
  }
  out += "]}";
  return true;
}

void History::forget(const std::string &package) {
  for (auto it = series_.lower_bound(package + "."); it != series_.end() && it->first.compare(0, package.size() + 1, package + ".") == 0; it = series_.erase(it)) core_.platform().big_free(it->second.ring);
}

History::Chosen History::chosen() {
  if (!read_chosen_) {
    read_chosen_ = true;
    std::string s;
    JsonDocument d;
    if (read_file(root_ + "/chosen.json", s, 4096) && !deserializeJson(d, s)) {
      has_chosen_ = true;
      for (JsonVariantConst v : d.as<JsonArrayConst>()) if (chosen_.size() < MAX_CHOSEN) chosen_.emplace_back(v[0] | "", v[1] | 0);
    }
  }
  if (has_chosen_) return chosen_;
  std::map<std::string, const Entity *> first;         // of each package
  for (auto &kv : core_.entities().all()) {
    const Entity &e = kv.second;
    if (!wanted(e) || e.value.type != ValueType::Number || e.type != "sensor") continue;
    const Entity *&f = first[e.package];
    if (!f || e.order < f->order) f = &e;
  }
  Chosen out;
  for (auto &f : first) if (out.size() < 4) out.emplace_back(f.second->id, (int) out.size());
  return out;
}

bool History::choose(const Chosen &c, std::string &err) {
  if (c.size() > MAX_CHOSEN) { err = "At most 8 values"; return false; }
  JsonDocument d;
  d.to<JsonArray>();
  for (auto &x : c) {
    if (!core_.entities().find(x.first) || x.second < 0 || x.second >= (int) MAX_CHOSEN) { err = "No such value"; return false; }
    JsonArray v = d.add<JsonArray>();
    v.add(x.first);
    v.add(x.second);
  }
  std::string s;
  serializeJson(d, s);
  if (!write_file(root_ + "/chosen.json", s, err)) return false;
  chosen_ = c;
  has_chosen_ = read_chosen_ = true;
  return true;
}

// ---------------------------------------------------------------- files, on the thread of work()
void History::tell_(const char *state, const std::string &err) {
  std::lock_guard<std::mutex> l(mu_);
  state_ = state;
  error_ = err;
}

void History::load_(HistoryFiles &f, int from_level) {
  int64_t now = core_.platform().now();
  auto place = [this](const HistoryName &n) -> int {
    std::lock_guard<std::mutex> l(mu_);
    auto it = places_.find(n.id);
    if (it != places_.end()) return names_[it->second].unit == n.unit && names_[it->second].meter == n.meter ? it->second : -1;
    if (names_.size() >= 65535) return -1;
    places_[n.id] = (uint16_t) names_.size();
    names_.push_back(n);
    return (int) names_.size() - 1;
  };
  for (int l = LEVELS - 1; l >= from_level; l--) {
    std::set<std::string> files;
    for (int64_t t = now - (int64_t) KEEP[l] * STEP[l]; t < now + 86400; t += 43200) files.insert(HistoryFiles::file_of(l, slot_of(l, std::min(t, now))));
    for (const std::string &name : files) {
      auto records = std::make_shared<std::vector<HistoryRecord>>(f.read(l, name, place));
      if (!records->empty()) core_.post([this, records] { fill_(*records); });
    }
  }
  core_.post([this] { mend_(); });
}

bool History::test_card_(std::string &err) {
  std::string path = card.path + "/KOPPLO/TEST.BIN", data(32768, 0), back;
  core_.platform().random(&data[0], data.size());
  mkdir((card.path + "/KOPPLO").c_str(), 0755);
  unlink(path.c_str());
  bool ok = append(path, data, err);
  if (ok && !read_file(path, back, data.size())) { ok = false; err = "it cannot be read"; }
  if (ok && back != data) { ok = false; err = "it gives back something else than was written"; }
  unlink(path.c_str());
  return ok;
}

void History::try_card_() {
  tell_("checking");
  std::string err, e;
  // If the hub restarts because of a card, it leaves that card alone afterwards.
  write_file(root_ + "/card_try", "1", e);
  HistoryCard::Result r = card.mount(err);
  bool mounted = r == HistoryCard::Ok;
  if (mounted && !test_card_(err)) r = HistoryCard::Failed;
  if (r == HistoryCard::Ok) {
    on_card_.reset(new HistoryFiles(card.path + "/KOPPLO", 0));
    if (!on_card_->open(err)) { r = HistoryCard::Failed; on_card_.reset(); }
  }
  if (r == HistoryCard::Ok) {
    load_(*on_card_, 0);
    uint64_t total = 0, free = 0;
    card.space(total, free);
    std::vector<std::string> days = on_card_->list(0);
    std::lock_guard<std::mutex> l(mu_);
    had_card_ = true;                                  // from now on it is waited for when it is out
    state_ = "ready"; error_.clear(); total_ = total; free_ = free; used_ = on_card_->used(); since_ = days.empty() ? "" : days[0].substr(0, 8);
  } else {
    if (mounted) card.unmount();
    tell_(r == HistoryCard::None ? "none" : r == HistoryCard::NoFormat ? "format" : "broken", err);
    if (r != HistoryCard::None) core_.platform().log('W', "card", "cannot be used: " + err);
  }
  unlink((root_ + "/card_try").c_str());
  card_at_ = core_.platform().millis() + (r == HistoryCard::None ? 30000 : r == HistoryCard::Ok || ++bad_tries_ < 3 ? 600000 : 6 * 3600000);      // somebody may put another one in, but one that never works is not asked all day
}

uint32_t History::work() {
  if (core_.platform().now() <= 0) return 1000;        // without the time there is nothing to write down
  std::string err;
  if (!loaded_) {
    loaded_ = true;
    if (own_.open(err)) load_(own_, 1); else core_.platform().log('E', "history", err);
    stopped_ = size_of(root_ + "/card_try") > 0;
    if (stopped_) { tell_("stopped"); core_.platform().log('W', "card", "left alone, because the hub restarted while it looked at it"); }
    card_at_ = core_.platform().millis() + 15000;      // the network and the packages first
    return 100;
  }
  std::deque<std::shared_ptr<const HistoryRecord>> own;
  std::vector<HistoryName> names;
  std::string asked;
  bool more;
  { std::lock_guard<std::mutex> l(mu_);
    own.swap(for_own_);
    asked.swap(asked_);
    more = !for_card_.empty();
    if (!own.empty() || (more && on_card_)) names = names_; }
  for (auto &r : own) if (!own_.add(*r, names, err)) { core_.platform().log('E', "history", "could not be written: " + err); break; }
  if (card.path.empty()) return 1000;

  if (asked == "format") {
    if (on_card_) { on_card_.reset(); card.unmount(); }
    tell_("formatting");
    bool ok = card.format(err);
    stopped_ = false;
    if (!ok) { tell_("broken", err); card_at_ = core_.platform().millis() + 600000; return 1000; }
  }
  if (!asked.empty()) { stopped_ = false; bad_tries_ = 0; if (!on_card_) try_card_(); return 100; }
  if (!on_card_) {
    if (!stopped_ && (int32_t) (core_.platform().millis() - card_at_) >= 0) try_card_();
    return 1000;
  }
  bool wrote = false;
  while (more) {
    std::shared_ptr<const HistoryRecord> r;
    { std::lock_guard<std::mutex> l(mu_); if (for_card_.empty()) break; r = for_card_.front(); }
    if (!on_card_->add(*r, names, err)) {              // it was pulled out, most likely. Nothing is lost if it soon comes back.
      on_card_.reset();
      card.unmount();
      tell_("none", err);
      card_at_ = core_.platform().millis() + 5000;
      return 1000;
    }
    wrote = true;
    std::lock_guard<std::mutex> l(mu_);
    if (!for_card_.empty() && for_card_.front() == r) for_card_.pop_front();
  }
  if (wrote) {
    uint64_t total = 0, free = 0;
    card.space(total, free);
    std::vector<std::string> days = on_card_->list(0);
    std::lock_guard<std::mutex> l(mu_);
    total_ = total; free_ = free; used_ = on_card_->used(); since_ = days.empty() ? "" : days[0].substr(0, 8); written_ = core_.platform().now();
  }
  return 1000;
}

std::string History::card_json() {
  std::lock_guard<std::mutex> l(mu_);
  if (card.path.empty()) return "{\"state\":\"no_slot\"}";
  std::string e;
  for (char c : error_) if (c != '"' && c != '\\' && (unsigned char) c >= 32) e += c;
  std::string s = "{\"state\":\"" + state_ + "\",\"error\":\"" + e + "\"";
  if (state_ == "ready") s += ",\"total\":" + std::to_string(total_) + ",\"free\":" + std::to_string(free_) + ",\"used\":" + std::to_string(used_) + ",\"since\":\"" + since_ + "\",\"written\":" + std::to_string(written_);
  return s + "}";
}

bool History::ask_card(const std::string &what, std::string &err) {
  if (card.path.empty()) { err = "This hub has no place for a memory card."; return false; }
  if (what != "again" && what != "format") { err = "Bad request"; return false; }
  std::lock_guard<std::mutex> l(mu_);
  if (state_ == "checking" || state_ == "formatting") { err = "The card is busy. Wait a moment."; return false; }
  asked_ = what;
  if (state_ != "ready" || what == "format") state_ = what == "format" ? "formatting" : "checking";
  return true;
}

}  // namespace kopplo
