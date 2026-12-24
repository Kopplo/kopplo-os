// The energy of the home: which values are the sun, the grid, the battery and the price, what flows now, and what each day used
// and cost. It keeps nothing of its own but the choice: the numbers come from the history. Only on the core's thread.
#pragma once
#include <ArduinoJson.h>
#include <cstdint>
#include <string>
#include <vector>

namespace kopplo {

class Core;

class Energy {
 public:
  static constexpr size_t MAX_SOURCES = 4, MAX_PARTS = 8;
  struct Setup {
    std::vector<std::string> made, bought, sold, charged, discharged;       // meters, in kWh
    std::vector<std::string> solar;                    // power now
    std::string grid, battery, level, price, sell;     // sell: what a sold kWh gives, empty is the same as the price
    bool grid_turned{false}, battery_turned{false};    // usual: plus is buying, plus is discharging
    double fee{0};                                     // on top of the price for each kWh bought: transfer, tax
    std::vector<std::string> parts;                    // meters of single devices, such as the car
    bool empty() const { return made.empty() && bought.empty() && solar.empty() && grid.empty() && charged.empty(); }
  };
  struct Now { double solar, grid, battery, level, home; };                 // W and percent, NAN: not known
  struct Use {
    std::vector<int64_t> at;
    int64_t end{0};
    std::vector<float> made, bought, sold, charged, discharged, home, paid, earned;       // for each hour, day or month, NAN: not known
    std::vector<std::vector<float>> parts;
  };
  static double total(const std::vector<float> &v);    // NAN when nothing is known

  Energy(Core &core, std::string root) : core_(core), root_(std::move(root)) {}
  const Setup &setup();                                // what the owner chose, or what the hub finds
  bool chosen() { setup(); return chosen_; }
  bool choose(JsonObjectConst j, std::string &err);    // an empty object: the hub finds them again
  Now now();
  bool use(const std::string &span, int back, Use &out, std::string &err);  // day, week, month or year of the calendar; back: 1 = the one before
  std::string power_of(const std::string &meter);      // the value with the power of the same device, empty: it has none
  std::string money();                                 // the unit of what it cost, empty without a price

  std::string json();                                  // the setup and what flows now
  bool use_json(const std::string &span, int back, std::string &out, std::string &err);
  void forget();                                       // starting over

 private:
  void find_();
  Core &core_;
  std::string root_;
  Setup setup_;
  bool chosen_{false}, read_{false};
  uint32_t found_at_{0};
};

}  // namespace kopplo
