// What the values were: every five minutes for two days, every hour for five weeks and every day for a
// year, in memory. The hours and days are also kept on the hub's own storage, and on a memory card
// everything is kept, for as long as there is room.
//
// Two threads: the core's thread samples and answers, and never touches a file. Files are read and
// written by the thread that calls work(), so a slow or broken card holds up nothing.
#pragma once
#include <atomic>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace kopplo {

class Core;
struct Entity;

// The files under one folder: M/20261223.BIN with the minutes of a day, H/20261223.BIN with its hours,
// D/2026.BIN with the days of a year, and NAMES.TXT that says which value each number stands for.
// Things are only added at the end, each with a checksum, so a power cut costs one record at most.
struct HistoryCell { uint16_t name; float v[3]; };      // mean, least, most. A meter: what it says, what was used, -
struct HistoryRecord { int level; int32_t slot; std::vector<HistoryCell> cells; };
struct HistoryName { std::string id, unit; bool meter; };

class HistoryFiles {
 public:
  HistoryFiles(std::string root, uint64_t limit) : root_(std::move(root)), limit_(limit) {}
  bool open(std::string &err);
  // Numbers in records are places in `names`, in memory; in the files they are places in NAMES.TXT.
  bool add(const HistoryRecord &r, const std::vector<HistoryName> &names, std::string &err);
  using NameOf = std::function<int(const HistoryName &)>;   // the place in memory, -1 = not wanted
  std::vector<HistoryRecord> read(int level, const std::string &file, const NameOf &name_of);
  std::vector<std::string> list(int level) const;      // oldest first
  uint64_t used() const { return used_; }
  static std::string file_of(int level, int32_t slot);

 private:
  bool drop_oldest_();
  std::string dir_(int level) const { return root_ + "/" + "MHD"[level]; }
  std::string root_;
  uint64_t limit_, used_{0};                           // limit 0: until the card is full
  std::vector<HistoryName> names_;
  std::map<std::string, uint16_t> places_;
};

// The memory card, given by the board. Only used on the thread of work().
struct HistoryCard {
  enum Result { Ok, None, NoFormat, Failed };          // NoFormat: a card, but not one with FAT32
  std::string path;                                    // empty: this board has no place for a card
  std::function<Result(std::string &err)> mount;
  std::function<void()> unmount;
  std::function<void(uint64_t &total, uint64_t &free)> space;
  std::function<bool(std::string &err)> format;        // erases it, and leaves it unmounted
};

class History {
 public:
  static constexpr int LEVELS = 3;
  static constexpr int32_t KEEP[LEVELS] = {576, 840, 400};
  static constexpr size_t MAX = 250;                   // values; each takes about 22 KB of the large memory
  static constexpr int SAMPLE_S = 10;

  History(Core &core, std::string root) : core_(core), root_(std::move(root)), own_(root_ + "/history", 2 * 1024 * 1024) {}
  ~History();
  HistoryCard card;                                    // before the first work()

  uint32_t loop();                                     // on the core's thread; ms until the next sample
  uint32_t work();                                     // on its own thread; ms until it wants to be called again

  // span: day, week, month or year; back: 1 = the one before.
  bool json(const std::vector<std::string> &ids, const std::string &span, int back, std::string &out, std::string &err);
  struct Line { bool meter{false}, yes_no{false}; std::vector<int64_t> at; std::vector<float> mean, min, max; int64_t end{0}; int step{0}; };   // step 0: days, which are not all as long
  bool line(const std::string &id, const std::string &span, int back, Line &out);
  // The hours (level 1) or days (level 2) that begin in [from, to) and of which something is known.
  struct Cell { int64_t at; float mean, used; };       // used: only for a meter, mean: only for the others
  std::vector<Cell> cells(const std::string &id, int level, int64_t from, int64_t to);
  static bool wanted(const Entity &e);                 // whether a value is something to draw

  // The values on the History page and the number of the color each one has: the same on the web page
  // and on the hub's screen. Until the owner has chosen, the first number of the first few packages.
  static constexpr size_t MAX_CHOSEN = 8;
  using Chosen = std::vector<std::pair<std::string, int>>;
  Chosen chosen();
  bool choose(const Chosen &c, std::string &err);

  void forget(const std::string &package);             // its values, in memory; the files keep them

  std::string card_json();                             // from any thread
  bool ask_card(const std::string &what, std::string &err);  // "again" or "format"
  size_t size() const { return series_.size(); }

 private:
  struct Series {
    uint16_t name{0};
    bool meter{false}, seen{false};
    double sum{0};
    uint32_t n{0};
    float min{0}, max{0}, last{0}, before{0};
    float *ring{nullptr};
  };
  float *cell_(const Series &s, int level, int32_t slot) const;
  bool read_(const Series &s, int level, int32_t slot, float v[3]) const;      // the running one as well
  bool gather_(const Series &s, int level, int32_t slot, float v[3]) const;    // from the level below
  Series *series_of_(const std::string &id, const std::string &unit, bool meter);
  void sample_(int64_t now);
  void begin_(int64_t now);
  void close_(int level, int32_t next);
  void fill_(const std::vector<HistoryRecord> &records);
  void mend_();
  void send_(HistoryRecord r);
  void load_(HistoryFiles &f, int from_level);
  void try_card_();
  bool test_card_(std::string &err);
  void tell_(const char *state, const std::string &err = "");

  Core &core_;
  std::string root_;
  std::map<std::string, Series> series_;
  Chosen chosen_;
  bool has_chosen_{false}, read_chosen_{false};
  int32_t at_[LEVELS]{0, 0, 0};                        // the slots that are filling now
  int64_t sampled_{0};

  std::mutex mu_;                                      // guards from here
  std::vector<HistoryName> names_;
  std::map<std::string, uint16_t> places_;
  std::deque<std::shared_ptr<const HistoryRecord>> for_own_, for_card_;
  std::string state_{"none"}, error_, asked_;
  uint64_t total_{0}, free_{0}, used_{0};
  std::string since_;                                  // the oldest file on the card
  bool had_card_{false};
  int64_t written_{0};

  HistoryFiles own_;                                   // only on the thread of work()
  std::unique_ptr<HistoryFiles> on_card_;
  bool loaded_{false}, stopped_{false};
  uint32_t card_at_{0};
  int bad_tries_{0};                                  // cards that did not work, since somebody asked
};

}  // namespace kopplo
