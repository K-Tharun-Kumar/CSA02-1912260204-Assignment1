#ifndef CONFIG_H
#define CONFIG_H
/* Assumed tariff. All money is in paise. Rates can be overridden with -D. */
#define METER_MAX      99999u   /* 5-digit register */
#define ROLL_HIGH      90000u   /* rollover only if prev >= this ... */
#define ROLL_LOW       10000u   /* ... and curr <= this */
#define MAX_UNITS      20000u
#define SLAB1_LIMIT    10u
#define SLAB2_LIMIT    30u
#define PEAK_START     18
#define PEAK_END       22
#define PEAK_PERCENT   120
#ifndef DOM_RATE1
#define DOM_RATE1      500
#endif
enum category { DOMESTIC, COMMERCIAL, CATEGORY_COUNT };
struct tariff { long long fee, r1, r2, r3; };
static const struct tariff TARIFF[CATEGORY_COUNT] = {
    [DOMESTIC]   = {  5000, DOM_RATE1,  800, 1200 },
    [COMMERCIAL] = { 15000,      1000, 1500, 2000 }
};
#endif
