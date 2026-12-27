#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <time.h>
#define N 10000000
int main(void) {
    printf("sizeof int=%zu unsigned=%zu long=%zu llong=%zu float=%zu double=%zu\n",
        sizeof(int), sizeof(unsigned), sizeof(long), sizeof(long long),
        sizeof(float), sizeof(double));
    printf("INT_MAX=%d UINT_MAX=%u LLONG_MAX=%lld\n", INT_MAX, UINT_MAX, LLONG_MAX);
    printf("FLT_DIG=%d DBL_DIG=%d\n", FLT_DIG, DBL_DIG);

    float f = 0.0f; double d = 0.0; long long p = 0;
    for (int i = 0; i < 100000; i++) { f += 0.10f; d += 0.10; p += 10; }
    printf("100000 x Rs0.10: float=%.6f double=%.10f paise=%lld\n", f, d, p);

    unsigned prev = 99995u, curr = 5u;
    unsigned used = (99999u + 1u - prev) + curr;
    printf("rollover units=%u\n", used);
    unsigned short a = 5, b = 10;
    printf("promotion: unsigned short 5-10 = %d (promoted to int)\n", a - b);

    volatile long long vp = 0; volatile double vd = 0;
    clock_t s = clock();
    for (int i = 0; i < N; i++) vp += 10;
    clock_t m = clock();
    for (int i = 0; i < N; i++) vd += 0.10;
    clock_t e = clock();
    printf("%d adds: integer %.3fs, double %.3fs\n", N,
        (double)(m - s) / CLOCKS_PER_SEC, (double)(e - m) / CLOCKS_PER_SEC);
    return 0;
}
    (void)vp; (void)vd;
