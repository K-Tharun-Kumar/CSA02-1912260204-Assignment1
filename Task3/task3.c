#include <stdio.h>
#include "../common/billing.h"
int main(void) {
    printf("domestic 5 units = %lld paise\n", bill(DOMESTIC, 5));
    printf("domestic 40 units = %lld paise\n", bill(DOMESTIC, 40));
    return 0;
}
