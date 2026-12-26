#ifndef PROOS_RTC64_H
#define PROOS_RTC64_H

#include <stdint.h>

typedef struct {
    uint16_t year;
    uint8_t  month;
    uint8_t  day;
    uint8_t  hour;
    uint8_t  minute;
    uint8_t  second;
} rtc_time_t;

uint8_t  rtc64_bcd_to_bin(uint8_t bcd);
uint64_t rtc64_to_unix(const rtc_time_t *t);
uint32_t pcspk64_pit_divisor(uint32_t freq_hz);

#endif
