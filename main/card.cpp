// The memory card, and the thread that writes down what the values were.
#include "app.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
#include "driver/gpio.h"
#include "driver/sdspi_host.h"
#include "driver/spi_master.h"
#include "esp_heap_caps.h"
#include "esp_ldo_regulator.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#endif

using namespace kopplo;

#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
// Over SPI, although the card is wired for more: the chip's card controller also carries the Wi-Fi, and
// a bad card there took the Wi-Fi down with it.
static constexpr const char *TAG = "card", *PATH = "/sd";
static constexpr gpio_num_t DATA_OUT = GPIO_NUM_39, UNUSED1 = GPIO_NUM_40, UNUSED2 = GPIO_NUM_41, SELECT = GPIO_NUM_42, CLOCK = GPIO_NUM_43, DATA_IN = GPIO_NUM_44;
static sdmmc_card_t *mounted;
static int speed = SDMMC_FREQ_DEFAULT;                 // kHz

static bool bus_on(std::string &err) {
  static bool powered;
  if (!powered) {                                      // the pins of the card have a supply of their own
    esp_ldo_channel_handle_t power;
    esp_ldo_channel_config_t c = {};
    c.chan_id = 4;
    c.voltage_mv = 3300;
    esp_err_t e = esp_ldo_acquire_channel(&c, &power);
    if (e != ESP_OK) ESP_LOGW(TAG, "power: %s", esp_err_to_name(e));     // the Wi-Fi chip has it on already
    powered = true;
    vTaskDelay(pdMS_TO_TICKS(50));
  }
  spi_bus_config_t b = {};
  b.mosi_io_num = DATA_IN;
  b.miso_io_num = DATA_OUT;
  b.sclk_io_num = CLOCK;
  b.quadwp_io_num = b.quadhd_io_num = -1;
  b.max_transfer_sz = 8192;
  esp_err_t e = spi_bus_initialize(SPI2_HOST, &b, SPI_DMA_CH_AUTO);
  if (e != ESP_OK) { err = esp_err_to_name(e); return false; }
  for (gpio_num_t p : {DATA_OUT, UNUSED1, UNUSED2, SELECT, DATA_IN}) gpio_set_pull_mode(p, GPIO_PULLUP_ONLY);
  return true;
}
static void bus_off() { spi_bus_free(SPI2_HOST); }

static sdspi_device_config_t pins() {
  sdspi_device_config_t d = SDSPI_DEVICE_CONFIG_DEFAULT();
  d.gpio_cs = SELECT;
  d.host_id = SPI2_HOST;
  return d;
}
static sdmmc_host_t host() {
  sdmmc_host_t h = SDSPI_HOST_DEFAULT();
  h.slot = SPI2_HOST;
  h.max_freq_khz = speed;
  return h;
}

// Whether there is a card and whether it gives any data, before anything is said about its format.
static HistoryCard::Result look(std::string &err) {
  sdmmc_host_t h = host();
  sdspi_device_config_t d = pins();
  sdspi_dev_handle_t dev;
  esp_err_t e = sdspi_host_init();
  if (e == ESP_OK) e = sdspi_host_init_device(&d, &dev);
  if (e != ESP_OK) { err = esp_err_to_name(e); return HistoryCard::Failed; }
  h.slot = dev;
  static sdmmc_card_t card;
  HistoryCard::Result r = HistoryCard::Ok;
  if ((e = sdmmc_card_init(&h, &card)) != ESP_OK) {
    // A bad card can stop answering at any point. If it has said anything at all, there is one.
    bool there = card.ocr || card.cid.name[0] || card.csd.capacity;
    r = there ? HistoryCard::Failed : HistoryCard::None;
    err = std::string("it does not start: ") + esp_err_to_name(e);
    static esp_err_t told;
    if (told != e) ESP_LOGW(TAG, "%s at %d kHz (%s, answers %08lx)", err.c_str(), speed, there ? card.cid.name : "nothing there", (unsigned long) card.ocr);
    told = e;
  } else {
    void *sector = heap_caps_malloc(512, MALLOC_CAP_DMA);
    e = sector ? sdmmc_read_sectors(&card, sector, 0, 1) : ESP_ERR_NO_MEM;
    free(sector);
    ESP_LOGI(TAG, "%s, %llu MB, %d kHz: %s", card.cid.name, (unsigned long long) card.csd.capacity * card.csd.sector_size / 1048576, speed, esp_err_to_name(e));
    if (e != ESP_OK) { r = HistoryCard::Failed; err = std::string("it cannot be read: ") + esp_err_to_name(e); }
  }
  sdspi_host_remove_device(dev);
  sdspi_host_deinit();
  return r;
}

static HistoryCard::Result mount(bool format, std::string &err) {
  if (!bus_on(err)) return HistoryCard::Failed;
  HistoryCard::Result r = HistoryCard::Failed;
  for (int s : {(int) SDMMC_FREQ_DEFAULT, 4000, 400}) {     // a card with a poor contact may manage slowly
    speed = s;
    r = look(err);
    if (r != HistoryCard::Failed) break;
  }
  if (r == HistoryCard::Ok) {
    esp_vfs_fat_mount_config_t c = {};
    c.format_if_mount_failed = format;
    c.max_files = 4;
    c.allocation_unit_size = 32768;
    sdmmc_host_t h = host();
    sdspi_device_config_t d = pins();
    esp_err_t e = esp_vfs_fat_sdspi_mount(PATH, &h, &d, &c, &mounted);
    if (e != ESP_OK) { r = e == ESP_FAIL && !format ? HistoryCard::NoFormat : HistoryCard::Failed; err = e == ESP_FAIL ? "it has no FAT32" : esp_err_to_name(e); mounted = nullptr; }
  }
  if (r != HistoryCard::Ok) bus_off();
  return r;
}
static void unmount() {
  if (!mounted) return;
  esp_vfs_fat_sdcard_unmount(PATH, mounted);
  mounted = nullptr;
  bus_off();
}
#endif

void card_start(Core &core) {
#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
  for (const char *t : {"sdmmc_common", "sdmmc_sd", "sdmmc_cmd", "sdspi_transaction", "sdspi_host", "vfs_fat_sdmmc"}) esp_log_level_set(t, ESP_LOG_NONE);   // an empty slot is asked every half minute
  HistoryCard &c = core.history.card;
  c.path = PATH;
  c.mount = [](std::string &err) { return mount(false, err); };
  c.unmount = unmount;
  c.space = [](uint64_t &total, uint64_t &free) { esp_vfs_fat_info(PATH, &total, &free); };
  c.format = [](std::string &err) {
    bool had = mount(false, err) == HistoryCard::Ok;
    bool ok = had ? esp_vfs_fat_sdcard_format(PATH, mounted) == ESP_OK : mount(true, err) == HistoryCard::Ok;
    if (had && !ok) err = "it could not be formatted";
    unmount();
    return ok;
  };
#endif
  xTaskCreate([](void *p) { for (;;) vTaskDelay(pdMS_TO_TICKS(((Core *) p)->history.work())); }, "history", 6144, &core, 2, nullptr);
}
