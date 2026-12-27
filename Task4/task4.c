#include <stdio.h>
#include "../common/billing.h"
/* One line per connection: ID CATEGORY(D/C) PREVIOUS CURRENT */
int main(void) {
    char line[128], cat, extra;
    long id, prev, curr;
    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "%9ld %c %9ld %9ld %c", &id, &cat, &prev, &curr, &extra) != 4
            || (cat != 'D' && cat != 'C')) {
            puts("REJECT: malformed line");
            continue;
        }
        unsigned units = 0;
        const char *why = consumption(prev, curr, &units);
        if (why) { printf("ID %ld REJECT: %s\n", id, why); continue; }
        enum category c = cat == 'D' ? DOMESTIC : COMMERCIAL;
        long long total = bill(c, units);
        printf("ID %ld units=%u fee=%lld usage=%lld total=Rs %lld.%02lld\n",
            id, units, TARIFF[c].fee, usage_charge(c, units), total / 100, total % 100);
    }
    return 0;
}
