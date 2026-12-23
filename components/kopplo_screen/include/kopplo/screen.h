// The hub's own screen: a home page with the values, a page per package, settings, and a clock that
// dims and then turns off. Drawn with LVGL, for any size. The board only has to give it an LVGL
// display, the touches and the backlight, so the same screen runs in the simulator.
//
// Everything here runs on the screen's own thread. It never waits for the core and the core never
// waits for it: questions go out with Core::post() and the answer is laid in `next_`.
#pragma once
#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "kopplo/api.h"
#include "kopplo/mover.h"
#include "lvgl.h"

namespace kopplo {

struct ScreenValue {
  std::string id, name, text;
  char look{0};                                        // 0 plain, d dim, o ok, w warning, b bad
  std::string control;                                 // switch, number, select, button; empty: only shown
  Value value;
  double min{0}, max{0}, step{0};
  std::vector<std::string> options;
};
struct ScreenChart {
  std::string id, name, unit;
  uint32_t rev{0};
  std::vector<Slot> slots;
};
struct ScreenCard {
  std::string id, name, note;
  bool bad{false};                                     // about the note
  size_t total{0};                                     // how many values the package has
  std::vector<ScreenValue> values;
  std::vector<ScreenChart> charts;
};
struct ScreenItem {                                    // a line in the list of integrations, automations or add-ons
  std::string id, name, below;
  char look{0};
  bool script{false}, on{false}, can_turn{true}, can_run{false};
};
struct ScreenCurves {                                  // one chart on the history page: the values that share a unit
  struct Line { std::string name; int color; std::vector<float> v; float lo, hi, sum; };
  std::string unit;
  bool meter{false}, yes_no{false};
  std::vector<int64_t> at;
  int64_t end{0};
  std::vector<Line> lines;
};
using Texts = std::map<std::string, std::string>;
struct ScreenData {                                    // one look at the hub, never changed once it is made
  std::string name, version, address, network, setup_name, load;
  bool setup{false}, online{false}, safe_mode{false}, clock_12h{false};
  size_t proposals{0};
  ScreenSettings settings;
  std::shared_ptr<const Texts> texts;
  std::vector<ScreenCard> cards;
  std::string page;                                    // what was asked for
  std::vector<ScreenItem> items;
  std::shared_ptr<const std::vector<ScreenCurves>> curves;
};

class ScreenBoard {
 public:
  virtual ~ScreenBoard() = default;
  virtual void backlight(int percent) = 0;             // 0 = off
  virtual void rotate(int degrees) = 0;                // sets the size of the LVGL display as well
  virtual bool touch(int &x, int &y) = 0;              // as the picture is turned; false: no finger
  Mover *mover{nullptr};                               // set by a board that can move its picture
};

class Screen {
 public:
  Screen(Core &core, Api &api, ScreenBoard &board) : core_(core), api_(api), board_(board) {}
  // {"sv": {"English text": "translation"}}; before start(). It has to stay where it is.
  const char *languages{"{}"};
  bool look_only{false};                               // nothing is switched, set or run: for tests with a pretended finger
  float fastest{0};                                    // how far a page follows the finger, in pixels per ms; 0 = all the way
  void start(lv_display_t *display);                   // LVGL is running and the display exists
  uint32_t loop();                                     // ms until it wants to be called again
  void use(const ScreenSettings &s);                   // from any thread
  enum class State { Awake, Clock, Off };
  State state() const { return state_; }

 private:
  enum class Page { Home, Package, History, Integrations, Automations, Addons, Settings };
  struct Shown { lv_obj_t *label, *control; std::string text; char look; };

  // On the core's thread
  std::shared_ptr<const ScreenData> look_(const std::string &package);
  ScreenCard card_(const Installed &p, bool all);
  ScreenValue value_(const Entity &e);
  std::string tc_(const char *text) const;             // t_ for the core's thread

  std::string t_(const char *text) const;
  void ask_();
  void take_();
  void go_(Page p, const std::string &package = "");
  void draw_();                                        // the whole page again
  void refresh_();                                     // only what differs
  std::string structure_() const;
  std::string wanted_() const;                         // what to ask the core for
  void items_on_the_core_(ScreenData &d, const std::string &page);
  bool wide_() const { return lv_display_get_horizontal_resolution(display_) > lv_display_get_vertical_resolution(display_); }
  void header_();
  void menu_(lv_obj_t *parent, const lv_font_t *font);
  void list_();
  void history_();
  void curves_(lv_obj_t *parent, size_t which);
  void draw_curves_(lv_event_t *e, const ScreenCurves &c, int at);
  std::shared_ptr<const std::vector<ScreenCurves>> curves_on_the_core_(const std::string &span);
  void home_();
  void settings_page_();
  void setup_();
  void draw_card_(lv_obj_t *parent, const ScreenCard &c, bool all);
  void row_(lv_obj_t *parent, const ScreenValue &v);
  void chart_(lv_obj_t *parent, const ScreenChart &c);
  void clock_page_();
  void tell_time_();
  void state_to_(State s);
  void change_(const std::string &id, const Value &v);
  void save_();
  const ScreenValue *find_(const std::string &id) const;
  const ScreenChart *find_chart_(const std::string &id) const;
  lv_obj_t *text_(lv_obj_t *parent, const std::string &s, const lv_font_t *font, uint32_t color);
  lv_obj_t *button_(lv_obj_t *parent, const std::string &s, std::function<void()> fn, bool main = false);
  lv_obj_t *box_(lv_obj_t *parent, lv_flex_flow_t flow);
  lv_obj_t *times_(lv_obj_t *parent, const std::vector<int> &choices, int now, std::function<void(int)> fn);
  void on_(lv_obj_t *o, lv_event_code_t code, std::function<void(lv_event_t *)> fn);
  static void show_(lv_obj_t *label, const std::string &s);

  Core &core_;
  Api &api_;
  ScreenBoard &board_;
  lv_display_t *display_{nullptr};
  lv_font_t *small_{nullptr}, *normal_{nullptr}, *title_{nullptr}, *big_{nullptr}, *huge_{nullptr};
  State state_{State::Awake};
  Page page_{Page::Home}, from_{Page::Home};           // from_: where a package's page was opened
  std::string package_, drawn_, span_{"day"};
  bool redraw_{true};                                  // later in loop(), never while an object handles a touch
  bool swallow_{false};                                // the touch that woke the screen does nothing else
  int x_{0}, y_{0};
  bool down_{false};
  uint32_t read_at_{0};
  std::shared_ptr<const ScreenData> data_;
  std::map<std::string, Shown> shown_;
  std::map<std::string, lv_obj_t *> charts_;
  std::map<std::string, uint32_t> held_;               // just changed here: the hub's old value is not shown meanwhile
  lv_obj_t *body_{nullptr}, *clock_{nullptr}, *clock_time_{nullptr}, *clock_date_{nullptr}, *clock_values_{nullptr};
  lv_obj_t *header_time_{nullptr}, *header_state_{nullptr}, *load_{nullptr};
  uint32_t asked_{0};
  int64_t minute_{-1};
  ScreenSettings settings_;

  std::mutex mu_;                                      // guards the next three
  std::shared_ptr<const ScreenData> next_;
  ScreenSettings new_settings_;
  bool have_settings_{false};
  std::atomic<bool> waiting_{false};
  // Only on the core's thread:
  uint32_t seen_rev_{0}, seen_shape_{0};
  std::string seen_;                                   // the rest that was seen, to tell whether anything is new
  std::shared_ptr<const Texts> texts_;
  std::string texts_language_, curves_of_;
  int64_t curves_at_{0};
  std::shared_ptr<const std::vector<ScreenCurves>> curves_now_;
};

}  // namespace kopplo
