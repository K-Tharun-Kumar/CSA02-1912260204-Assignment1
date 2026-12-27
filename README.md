# CSA02 Assignment 1 (CO1): Water billing
Name: Tharun Kumar   Register No: 1912260204
Repository: CSA02-1912260204-Assignment1
GitHub link: https://github.com/K-Tharun-Kumar/CSA02--1912260204--Assignment1
Compiler: gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0

Build: `gcc -Wall -Wextra -std=c11 TaskN/taskN.c -o run && ./run`
Task 4: `./run < Task4/input.txt`
Tariffs are assumed; see common/config.h. Task 1 is in Task1/analysis.md.

## Task 2: Types
Money: long long paise. Readings: unsigned after validation. float/double cannot hold 0.10 exactly; output.txt shows the drift. float is far off, double slightly off, paise exact.
Rollover: (99999 + 1 - prev) + curr. It is only used after the range check, so it cannot go negative. Types narrower than int are promoted to int, so 5 - 10 gives -5; unsigned int arithmetic wraps instead.
Per value: long long 8 bytes, double 8, float 4. Addition timings are in output.txt and depend on the machine.

## Task 3: Preprocessor
#define for limits and overridable rates, enum for categories, a const struct table for typed tariffs. Macros have no type or scope; const objects have both.
Tariff change: add -DDOM_RATE1=600 (output_changed.txt). 40 units goes from 38000 to 39000 paise without editing any calculation.
Diagnostics: -DDEBUG enables TRACE (output_debug.txt); billing logic is unchanged.
Repeated literals risk partial updates and hide meaning; central names are changed once, though macros are harder to inspect in a debugger.

## Task 4: Build and evaluate
Correction made: the first build warned about unused static functions in the shared header (-Wunused-function). Declaring them static inline fixed it.
Stages: preprocessing (includes, macros), compilation (to assembly), assembly (to object file), linking (with the C library).
Test table: input.txt lines against output.txt cover normal, zero, both slab limits and just above, rollover, backwards, negative, too large and malformed. Expected totals in Rs, IDs 1-7: 50, 100, 108, 260, 272, 570, 100. IDs 8-10 and "hello" rejected. All matched.
Named intermediate steps cost the same arithmetic in practice (temporaries are usually optimised away) and make errors easier to locate than one long expression.
Release decision: usable as a prototype, not ready for a district.
1. No duplicate-ID or history check. Fix: keep a database of previous readings.
2. Tariffs are compiled in. Fix: load a versioned tariff file.

## Task 5: Extension and recommendation
Each interval is charged as usage(used + units) - usage(used), so slab logic is written once. Peak hours 18:00-21:59 add 20%. The fee is charged once a month.
Test matrix (Task5/output.txt): zero = fee only; slab cases = boundaries; commercial = second tariff; peak start/end = time boundaries; rollover = wrap; max/too many = upper limit; backwards, negative, over register, bad hour = rejection reasons; 1,000,000 records = volume.
Named constants are simple for two periods; a table of {start, end, percent} scales better, at the cost of a short lookup.
Recommendation: modify. The slab and validation code can be kept, but billing each interval as a separate bill would repeat the fee and restart the slabs, so monthly account state is needed. The multi-interval test (0-10 then 10-11 units) gives 10800 paise, the same as one 11-unit bill, with one fee.

## How this supports correctness
Integer paise gives exact totals, central constants avoid inconsistent rates, validation stops bad readings, and -Wall -Wextra catches suspicious code. Fixed assumptions such as long size should be checked on other platforms.

## Reflection

One important design decision in my water-billing program was to store all money as integer paise in a long long instead of using float or double rupees. My test added Rs 0.10 one lakh times: float drifted by more than a rupee, double showed a very small error, and integer paise gave exactly Rs 10,000. I also kept tariff rates, slab limits and meter limits in one configuration header, so a tariff revision does not require editing several calculations.

A defect found during testing was that the first build produced unused-function warnings because some files included the shared billing header without calling every function. Declaring those functions static inline removed the warnings. A remaining limitation is that the program does not detect duplicate connection IDs or compare the previous reading with stored history, so a wrongly entered previous reading can still produce a bill if it passes the range checks.

In a future version, I would load versioned tariffs from a file and save each connection's last accepted reading. This would allow rates to change without recompiling and would let the program reject readings that do not match earlier records.
