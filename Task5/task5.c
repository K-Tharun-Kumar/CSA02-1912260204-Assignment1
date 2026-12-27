#include <stdio.h>
#include <string.h>
#include "../common/billing.h"
struct account { unsigned used; long long total; };   /* one month */
static long accepted, rejected;

/* The fee is charged once when the month opens; slabs use cumulative units. */
static const char *add_interval(struct account *a, enum category c,
                                long prev, long curr, int hour) {
    unsigned u = 0;
    const char *why = hour < 0 || hour > 23 ? "bad hour" : consumption(prev, curr, &u);
    if (!why && u > MAX_UNITS - a->used) why = "monthly limit exceeded";
    if (why) { rejected++; return why; }
    long long charge = usage_charge(c, a->used + u) - usage_charge(c, a->used);
    if (hour >= PEAK_START && hour < PEAK_END) charge = charge * PEAK_PERCENT / 100;
    a->used += u; a->total += charge; accepted++;
    return NULL;
}
struct test { const char *name; enum category c; long prev, curr; int hour;
              const char *reason; long long want; };
int main(void) {
    const struct test t[] = {
        {"zero",          DOMESTIC, 100, 100, 10, NULL, 5000},
        {"slab1 limit",   DOMESTIC, 100, 110, 10, NULL, 10000},
        {"above slab1",   DOMESTIC, 100, 111, 10, NULL, 10800},
        {"slab2 limit",   DOMESTIC, 100, 130, 10, NULL, 26000},
        {"above slab2",   DOMESTIC, 100, 131, 10, NULL, 27200},
        {"commercial",    COMMERCIAL, 100, 131, 10, NULL, 57000},
        {"peak start",    DOMESTIC, 0, 10, 18, NULL, 11000},
        {"peak end",      DOMESTIC, 0, 10, 22, NULL, 10000},
        {"rollover",      DOMESTIC, 99995, 5, 10, NULL, 10000},
        {"max units",     DOMESTIC, 0, 20000, 10, NULL, 23990000},
        {"too many",      DOMESTIC, 0, 20001, 10, "implausible consumption", 0},
        {"backwards",     DOMESTIC, 500, 400, 10, "current below previous", 0},
        {"negative",      DOMESTIC, -1, 10, 10, "negative reading", 0},
        {"over register", DOMESTIC, 0, 100000, 10, "reading too large", 0},
        {"bad hour",      DOMESTIC, 0, 10, 24, "bad hour", 0},
    };
    int n = sizeof t / sizeof t[0], pass = 0;
    for (int i = 0; i < n; i++) {
        struct account a = {0, TARIFF[t[i].c].fee};
        const char *why = add_interval(&a, t[i].c, t[i].prev, t[i].curr, t[i].hour);
        int ok = t[i].reason ? why && !strcmp(why, t[i].reason)
                             : !why && a.total == t[i].want;
        pass += ok;
        printf("%-14s expected=%lld %s actual=%lld %s %s\n", t[i].name, t[i].want,
            t[i].reason ? t[i].reason : "", why ? 0 : a.total, why ? why : "",
            ok ? "PASS" : "FAIL");
    }
    printf("%d/%d passed; processed=%ld accepted=%ld rejected=%ld\n",
           pass, n, accepted + rejected, accepted, rejected);

    struct account m = {0, TARIFF[DOMESTIC].fee};
    add_interval(&m, DOMESTIC, 0, 10, 10);
    add_interval(&m, DOMESTIC, 10, 11, 10);
    printf("multi-interval expected=10800 actual=%lld %s\n", m.total, m.total == 10800 ? "PASS" : "FAIL");

    accepted = rejected = 0;
    long long grand = 0;
    for (long i = 0; i < 1000000; i++) {
        struct account a = {0, TARIFF[DOMESTIC].fee};
        add_interval(&a, DOMESTIC, 0, 10, 10);
        grand += a.total;
    }
    printf("volume: accepted=%ld total=%lld %s\n", accepted, grand,
           grand == 10000000000LL ? "PASS" : "FAIL");
    return 0;
}
