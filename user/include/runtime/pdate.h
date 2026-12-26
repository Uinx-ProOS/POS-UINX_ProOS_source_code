#ifndef PROOS_RT_PDATE_H
#define PROOS_RT_PDATE_H

#include <stdint.h>

typedef struct { int year, month, day; } pdate_t;

int     pdate_is_leap(int year);
int64_t pdate_to_days(pdate_t d);
pdate_t pdate_from_days(int64_t z);

#endif
