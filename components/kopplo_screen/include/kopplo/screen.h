// The hub's own screen: a home page with the values, a page per package, settings, and a clock that
// dims and then turns off. Drawn with LVGL, for any size. The board only has to give it an LVGL
// display, the touches and the backlight, so the same screen runs in the simulator.
//
// Everything here runs on the screen's own thread. It never waits for the core and the core never
// waits for it: questions go out with Core::post() and the answer is laid in `next_`.
#pragma once
#include <atomic>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "kopplo/api.h"
#include "kopplo/glide.h"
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
  std::string unit;
  char kind{'t'};                                      // b yes or no, n number, o one of its options, t text
  std::string beside;                                  // shown before the control: how warm it is
  char beside_look{0};
  std::string card;                                    // the page behind the row, when it stands for a whole device
};
struct ScreenChart {
  std::string id, name, unit;
  uint32_t rev{0};
  std::vector<Slot> slots;
};
struct ScreenCard {
  std::string id, name, room, note;                    // id: "<package>/<device>", or only the package for its thermostats on one floor
  std::string over;                                    // small, above the name
  bool bad{false};                                     // about the note
  size_t total{0};                                     // how many values the package has
  std::vector<ScreenValue> values;
  std::vector<ScreenChart> charts;
};
struct ScreenItem {                                    // a card in the list of integrations, automations or add-ons
  std::string id, name, state, text, note, small;      // state: at the right of the name; note: what is wrong
  char look{0}, note_look{0};                          // of the state and the note
  std::string update;                                  // the version it can be updated to
  bool package{false}, on{false}, settings{false}, needs_settings{false}, active{false}, by_ai{false};
};
struct ScreenFound { std::string id, name, devices; bool installed; };       // on the home network, not set up yet
struct ScreenUpdate { std::string id, name, text, error; std::vector<std::string> more; bool busy, skipped; };
struct ScreenFact {                                    // something on the settings page
  std::string key, text;
  char look{0};
  int part{-1};                                        // percent, drawn as a bar
};
struct ScreenCurves {                                  // one chart on the history page: the values that share a unit
  struct Line { std::string name; int color; std::vector<float> v; float lo, hi, sum; bool below{false}; };
  std::string unit;
  bool meter{false}, yes_no{false}, stacked{false};    // stacked: the lines on each other, those "below" under zero
  std::vector<int64_t> at;
  int64_t end{0};
  std::vector<Line> lines;
};
struct ScreenEnergy {                                  // the energy page
  Energy::Now now{NAN, NAN, NAN, NAN, NAN};
  bool solar{false}, grid{false}, battery{false};      // what there is
  struct Part { std::string name; float value; };
  std::vector<Part> powers;                            // what the largest devices use now
  struct Used {                                        // of the chosen time
    std::shared_ptr<const std::vector<ScreenCurves>> curves;
    std::vector<std::pair<std::string, std::string>> facts, parts;
  };
  std::shared_ptr<const Used> used;
};
using Texts = std::map<std::string, std::string>;
struct ScreenData {                                    // one look at the hub, never changed once it is made
  std::string name, address, setup_name;
  bool setup{false}, online{false}, safe_mode{false}, clock_12h{false};
  size_t proposals{0};
  ScreenSettings settings;
  std::shared_ptr<const Texts> texts;
  std::vector<ScreenCard> cards;
  std::string page;                                    // what was asked for
  std::string title;                                   // of a package with several devices
  std::vector<ScreenItem> items;
  std::vector<ScreenFound> found;
  int searched{-1};                                    // devices that answered; -1: not searched, -2: searching, -3: cannot
  std::vector<ScreenUpdate> updates;
  bool update_alone{false};
  int new_versions{0};
  std::vector<ScreenFact> facts;
  std::string shape;                                   // decides which facts and buttons there are
  std::shared_ptr<const std::vector<ScreenCurves>> curves;
  std::shared_ptr<const ScreenEnergy> energy;
};

class ScreenBoard {
 public:
  virtual ~ScreenBoard() = default;
  virtual void backlight(int percent) = 0;             // 0 = off
  virtual void rotate(int degrees) = 0;                // sets the size of the LVGL display as well
  virtual bool touch(int &x, int &y) = 0;              // as the picture is turned; false: no finger
  // While the page moves: waits until the next picture may be begun and gives the time it is made for, in us. A
  // board that knows when its glass is refreshed gives every picture the same number of refreshes: an even
  // pace looks smoother than a higher one that changes.
  virtual uint32_t next_picture() { return lv_tick_get() * 1000; }
  virtual int reach() { return 10000; }                // how many rows a page may move from one picture to the next to keep that pace
  Mover *mover{nullptr};                               // set by a board that can move its picture
};

class Screen {
 public:
  Screen(Core &core, Api &api, ScreenBoard &board) : core_(core), api_(api), board_(board) {}
  // {"sv": {"English text": "translation"}}; before start(). It has to stay where it is.
  const char *languages{"{}"};
  bool look_only{false};                               // nothing is switched, set or run: for tests with a pretended finger
  void start(lv_display_t *display);                   // LVGL is running and the display exists
  uint32_t loop();                                     // ms until it wants to be called again
  uint32_t spent[3]{};                                 // ms of the last loop(): asking, building the page, drawing it
  bool moving() const { return moving_; }              // a finger is down, or the page glides
  void use(const ScreenSettings &s);                   // from any thread
  enum class State { Awake, Clock, Off };
  State state() const { return state_; }

 private:
  enum class Page { Home, Package, History, Integrations, Automations, Addons, Settings };
  struct Shown { lv_obj_t *label, *control; std::string text; char look; };
  // On top of the page, see panels.cpp
  struct Panel {
    uint32_t number{0};
    lv_obj_t *screen{nullptr}, *page{nullptr}, *body{nullptr}, *buttons{nullptr}, *main{nullptr}, *error{nullptr}, *keys{nullptr}, *typing{nullptr};
    std::vector<lv_obj_t *> fields;
    std::function<void()> again;                       // every `pace` ms, while it is the one that shows
    uint32_t pace{1000}, at{0};
  };
  enum class Typing { Text, Number, Secret };
  struct Pick {
    std::string title, hint, rows, none, button, sign;   // rows: made with row_text(); sign: instead of a tick
    std::vector<std::string> chosen;
    size_t most{1};                                    // more than one: ticks, and a button when ready
    bool search{true};                                 // a field to search in, when the list is long
    bool instead{false}, stay{false};                  // instead of the panel that shows; stay open after choosing
    std::function<void(const std::vector<std::string> &)> done;
  };
  struct Draft;                                        // an automation that is being changed
  using Answer = std::function<void(int status, JsonDocument &d)>;

  // On the core's thread
  std::shared_ptr<const ScreenData> look_(const std::string &package);
  void cards_of_(const Installed &p, const std::string &only, bool all, std::vector<ScreenCard> &to);
  ScreenValue value_(const Entity &e);
  void thermostats_(std::vector<ScreenCard> &cards);
  void home_cards_(std::vector<ScreenCard> &cards, bool hidden_too);
  static std::string key_of(const ScreenCard &c) { return c.id.find('/') == std::string::npos ? c.id + "@" + c.room : c.id; }
  void arrange_();
  std::string tc_(const char *text) const;             // t_ for the core's thread
  std::string story_(const Automation &a);
  std::string clash_(const Core::Clash &c, const std::string &who) const;
  std::string category_(const std::string &c) const;
  std::string value_rows_(const std::function<bool(const Entity &)> &fits);
  void facts_on_the_core_(ScreenData &d);
  std::vector<ScreenCurves> curves_of_the_(const History::Chosen &chosen, const std::string &span, int back);
  ApiResponse api_on_the_core_(const std::string &method, const std::string &path, const std::string &body);
  static bool drawable_(const Entity &e);

  // Questions to the hub and their answers. An answer comes on the screen's thread, unless the panel that asked is gone.
  void later_(uint32_t panel, std::function<void()> fn);
  void ask_core_(std::function<std::function<void()>()> job);
  void call_(const std::string &method, const std::string &path, const std::string &body, Answer done);
  void send_(const std::string &method, const std::string &path, const std::string &body, std::function<void()> then);
  void do_inbox_();

  Panel *panel_at_(uint32_t number);
  Panel &panel_(const std::string &title, bool instead, const char *leave);
  void main_(Panel &p, const std::string &s, std::function<void()> fn, bool bad = false);
  void busy_(bool on);
  void wrong_(const std::string &text);
  void leave_(uint32_t number = 0);
  void leave_all_();
  void wait_(Panel &p, const std::string &s);
  void tell_(const std::string &title, const std::string &text, bool instead = false);
  Panel &confirm_(const std::string &title, const std::string &text, const std::string &button, bool bad, std::function<void()> fn, bool instead = false);
  void owner_(std::function<void()> then);
  lv_obj_t *words_(lv_obj_t *parent, const std::string &s, uint32_t color = 0xE8EAED, const lv_font_t *font = nullptr);
  lv_obj_t *field_(Panel &p, const std::string &label, const std::string &value, Typing kind, const std::string &hint = "", lv_obj_t *parent = nullptr);
  void type_in_(lv_obj_t *field);
  void stop_typing_();
  void key_(const std::string &s);
  void type_(const std::string &title, const std::string &value, Typing kind, const std::string &below, std::function<bool(const std::string &, std::string &)> done);
  lv_obj_t *choice_(lv_obj_t *parent, const std::string &label, const std::string &now, std::function<void(lv_obj_t *)> fn);
  lv_obj_t *item_(lv_obj_t *parent, const std::string &name, const std::string &below, const std::string &right, std::function<void()> fn);
  lv_obj_t *tick_(lv_obj_t *parent, const std::string &label, bool on);
  static std::string row_text(const std::string &id, const std::string &group, const std::string &name, const std::string &note, const std::string &words = "", bool later = false);
  void pick_(Pick p);

  // What is done on panels, see tasks.cpp and rules.cpp
  void add_(const std::string &type, const std::string &kind = "");
  void about_(const std::string &id);
  void install_(const std::string &id);
  void update_(const std::vector<ScreenUpdate> &list);
  void remove_(const std::string &id, const std::string &name);
  void package_settings_(const std::string &id, bool first);
  void settings_form_(const std::string &id, std::shared_ptr<JsonDocument> d, std::shared_ptr<std::map<std::string, std::string>> rows);
  void home_form_();
  void town_(std::function<void(const std::string &, const std::string &, double, double)> done);
  void wifi_();
  void wifi_list_();
  void wifi_join_(const std::string &ssid, bool secure, const std::string &error);
  void resources_();
  void log_();
  void web_only_(Panel &p, const std::string &why);
  void ai_();
  void tailscale_();
  void password_();
  void restarting_();
  void restart_();
  void start_over_();
  void erase_card_();
  void names_(const std::string &id);                  // of a device: its name, room and values
  void choose_values_();
  void info_(const std::string &id, const std::string &name, const std::string &span = "day");
  void new_automation_();
  void change_automation_(const std::string &id);
  void edit_automation_(const std::string &from);
  void draw_draft_(std::shared_ptr<Draft> d);
  void time_(int now, std::function<void(int)> done);
  std::vector<std::string> week_(bool core) const;
  std::vector<std::pair<std::string, std::string>> spans_() const;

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
  void history_tabs_();
  void energy_page_();
  void draw_flow_(lv_event_t *e);
  void energy_on_the_core_(ScreenData &d, const std::string &span, int back);
  void curves_(lv_obj_t *parent, std::shared_ptr<const std::vector<ScreenCurves>> all, size_t which);
  std::vector<lv_obj_t *> columns_(int most);
  void card_of_(lv_obj_t *parent, const ScreenItem &i);
  void act_(const std::string &method, const std::string &path, const std::string &body = "");
  void draw_curves_(lv_event_t *e, const ScreenCurves &c, int at);
  std::shared_ptr<const std::vector<ScreenCurves>> curves_on_the_core_(const std::string &span, int back);
  void home_();
  void light_menu_();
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
  uint32_t went_{0};                                  // when another page was asked for
  std::vector<std::pair<Page, lv_obj_t *>> menu_buttons_;
  Page page_{Page::Home}, from_{Page::Home};           // from_: where a package's page was opened
  std::string above_;                                  // the package whose devices were shown before this one
  std::string package_, drawn_, span_{"day"};
  bool redraw_{true};                                  // later in loop(), never while an object handles a touch
  bool swallow_{false};                                // the touch that woke the screen does nothing else
  int x_{0}, y_{0};
  std::shared_ptr<const ScreenData> data_;
  std::map<std::string, Shown> shown_;
  std::map<std::string, lv_obj_t *> charts_;
  std::map<std::string, uint32_t> held_;               // just changed here: the hub's old value is not shown meanwhile
  lv_obj_t *body_{nullptr}, *clock_{nullptr}, *clock_box_{nullptr}, *clock_time_{nullptr}, *clock_date_{nullptr}, *clock_values_{nullptr};
  lv_obj_t *header_time_{nullptr}, *header_state_{nullptr};
  uint32_t asked_{0};
  int64_t minute_{-1};
  ScreenSettings settings_;
  int back_{0};                                        // history: so many days, weeks, months or years ago
  bool lab_{false};                                    // automations: the owner's scripts instead
  bool energy_{false};                                 // history: where the energy goes instead of chosen values
  lv_obj_t *flow_{nullptr};
  std::string flow_seen_;
  Glide glide_;
  lv_indev_t *finger_{nullptr};
  uint32_t felt_at_{0}, still_at_{0}, made_for_{0};
  float at_x_{0}, at_y_{0};                            // where the page thinks the finger is
  float passed_{0};                                    // seconds from the last picture to this one
  bool pressed_{false};
  void follow_();
  bool moving_{false};
  uint32_t move_(uint32_t pace_of_touch = 8);          // the finger, the glide and the next picture
  std::vector<std::unique_ptr<Panel>> panels_;         // the last one shows
  lv_obj_t *base_{nullptr};                            // the page under them
  uint32_t panel_number_{0}, open_until_{0};           // open_until_: the owner has typed the password not long ago
  int shift_{0};

  std::mutex mu_;                                      // guards the next four
  std::shared_ptr<const ScreenData> next_;
  ScreenSettings new_settings_;
  bool have_settings_{false};
  std::vector<std::pair<uint32_t, std::function<void()>>> inbox_;
  std::atomic<bool> waiting_{false};
  // Only on the core's thread:
  uint32_t seen_rev_{0}, seen_shape_{0};
  std::string seen_;                                   // the rest that was seen, to tell whether anything is new
  std::shared_ptr<const Texts> texts_;
  std::string texts_language_, curves_of_;
  int64_t curves_at_{0};
  std::shared_ptr<const std::vector<ScreenCurves>> curves_now_;
  std::string energy_of_;
  int64_t energy_at_{0};
  std::shared_ptr<const ScreenEnergy::Used> energy_now_;
};

}  // namespace kopplo
