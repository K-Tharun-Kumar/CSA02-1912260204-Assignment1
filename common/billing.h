#ifndef BILLING_H
#define BILLING_H
#include <stdio.h>
#include "config.h"
#ifdef DEBUG
#define TRACE(...) fprintf(stderr, __VA_ARGS__)
#else
#define TRACE(...) ((void)0)
#endif

/* Returns NULL and sets *units, or returns the reason for rejection. */
static inline const char *consumption(long prev, long curr, unsigned *units) {
    if (prev < 0 || curr < 0) return "negative reading";
    if (prev > (long)METER_MAX || curr > (long)METER_MAX) return "reading too large";
    if (curr >= prev) *units = (unsigned)(curr - prev);
    else if (prev >= (long)ROLL_HIGH && curr <= (long)ROLL_LOW)
        *units = (METER_MAX + 1u - (unsigned)prev) + (unsigned)curr;
    else return "current below previous";
    if (*units > MAX_UNITS) return "implausible consumption";
    return NULL;
}
static inline long long usage_charge(enum category c, unsigned u) {
    const struct tariff *t = &TARIFF[c];
    unsigned a = u < SLAB1_LIMIT ? u : SLAB1_LIMIT;
    unsigned b = u > SLAB1_LIMIT ? (u < SLAB2_LIMIT ? u : SLAB2_LIMIT) - SLAB1_LIMIT : 0u;
    unsigned d = u > SLAB2_LIMIT ? u - SLAB2_LIMIT : 0u;
    TRACE("slab units %u %u %u\n", a, b, d);
    return a * t->r1 + b * t->r2 + d * t->r3;
}
static inline long long bill(enum category c, unsigned u) {
    return TARIFF[c].fee + usage_charge(c, u);
}
#endif
