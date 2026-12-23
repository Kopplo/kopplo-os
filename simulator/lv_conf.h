/* LVGL on a computer. On the board the same choices are in sdkconfig.defaults. */
#ifndef LV_CONF_H
#define LV_CONF_H
#define LV_COLOR_DEPTH 16
#define LV_USE_STDLIB_MALLOC LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB
#define LV_DEF_REFR_PERIOD 16
#define LV_USE_TINY_TTF 1
#define LV_TINY_TTF_CACHE_KERNING_CNT 0   /* LVGL 9.4 mixes up the widths in it; each letter keeps its own anyway */
#define LV_USE_QRCODE 1
#define LV_USE_CANVAS 1
#endif
