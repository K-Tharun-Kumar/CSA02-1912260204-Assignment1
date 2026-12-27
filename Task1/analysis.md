# Task 1: Requirements and data
| Data | Kind | C type | Valid range / note |
|---|---|---|---|
|connection id|input|long|up to 9 digits|
|category|input|char, then enum|D or C|
|previous, current reading|input|long for parsing|0..99999|
|hour (Task 5)|input|int|0..23|
|consumption|intermediate|unsigned|0..20000|
|usage charge, total|output|long long paise|never negative, may be large|
|fee, rates, limits, peak percent|configuration|#define / const|fixed during a run|

Readings vary per record, so they are variables. Tariffs change only by revision, so they are constants. No input may be fractional (whole units); money is exact in paise. Negative input is invalid.

Assumed rules: register 0..99999; rollover only when previous >= 90000 and current <= 10000; slabs are 0-10, 11-30, 31+ and incremental (the boundary unit belongs to the lower slab).

Validation and correctness rules:
1. Reject negative readings.
2. Reject readings above 99999.
3. Reject current < previous unless the rollover rule applies.
4. Reject consumption above 20000.
5. Reject unknown category or a malformed line.
6. total = fee + slab charges, and zero consumption costs only the fee.

Fixed-width strings (e.g. "00123"): check the length is 5 and every character is a digit, then convert with value = value*10 + (ch - '0') and range check. Storage: 6 bytes with terminator versus 4 for unsigned. Comparing: up to 5 character comparisons (memcmp works at equal width) versus one integer comparison.
