// LVGL's memory: from the large external RAM, so the fast memory stays free for the network.
#include "lvgl.h"
#if LV_USE_STDLIB_MALLOC == LV_STDLIB_CUSTOM
#include "esp_heap_caps.h"
#define BIG (MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT)
void lv_mem_init(void) {}
void lv_mem_deinit(void) {}
lv_mem_pool_t lv_mem_add_pool(void *mem, size_t bytes) { (void) mem; (void) bytes; return NULL; }
void lv_mem_remove_pool(lv_mem_pool_t pool) { (void) pool; }
void *lv_malloc_core(size_t size) { return heap_caps_malloc(size, BIG); }
void *lv_realloc_core(void *p, size_t size) { return heap_caps_realloc(p, size, BIG); }
void lv_free_core(void *p) { heap_caps_free(p); }
void lv_mem_monitor_core(lv_mem_monitor_t *m) { (void) m; }
lv_result_t lv_mem_test_core(void) { return LV_RESULT_OK; }
#endif
