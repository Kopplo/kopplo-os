// What went wrong, kept over a restart, and how well each package gets through to its devices.
#pragma once
#include <cstdint>
#include <deque>
#include <map>
#include <string>

namespace kopplo {

class Platform;

class Journal {
 public:
  static constexpr size_t MAX_LINES = 120, MAX_TEXT = 300;
  static constexpr uint32_t SAVE_SOON = 5000, SAVE_AGAIN = 600000;      // the flash wears out: at most every ten minutes
  static constexpr int HOURS = 24;

  Journal(Platform &platform, std::string file) : platform_(platform), file_(std::move(file)) {}
  void load();
  // The same trouble again only counts up, unless `anew`.
  void add(char level, const std::string &from, const std::string &text, bool anew = false);
  void tally(const std::string &package, bool ok, const std::string &why, uint32_t ms);       // one answer, or none
  void forget(const std::string &package) { health_.erase(package); }
  void clear();                                        // the lines, not the counts
  uint32_t work();                                     // saves when it is time; ms until the next time
  bool save();

  struct Line { int64_t first, last; char level; std::string from, text; uint32_t times; };
  const std::deque<Line> &lines() const { return lines_; }
  struct Health {
    uint16_t ok[HOURS]{}, bad[HOURS]{};
    uint32_t hour{0}, slowest{0};                      // the hour that was counted last, since the start
    float usual{0};                                    // ms until an answer comes
    int64_t last_ok{0}, last_bad{0};
    std::string why;
  };
  // Of the last 24 hours, or since the hub started.
  void count(const std::string &package, uint32_t &ok, uint32_t &bad) const;
  const std::map<std::string, Health> &health() const { return health_; }

 private:
  uint32_t hour_() const;
  static void turn_(Health &h, uint32_t hour);         // empties the hours that have passed
  Platform &platform_;
  std::string file_;
  std::deque<Line> lines_;
  std::map<std::string, Health> health_;
  bool changed_{false}, saved_{false};
  uint32_t changed_at_{0}, saved_at_{0};
};

}  // namespace kopplo
