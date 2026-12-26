#include "drivers/rtc64.h"

uint8_t rtc64_bcd_to_bin(uint8_t bcd) {
    return (uint8_t)((bcd & 0x0Fu) + ((bcd >> 4) * 10u));
}

static int is_leap(uint32_t y) {
    return (y % 4u == 0 && y % 100u != 0) || (y % 400u == 0);
}

uint64_t rtc64_to_unix(const rtc_time_t *t) {
    if (!t || t->year < 1970) return 0;
    static const uint16_t mdays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    uint64_t days = 0;
    for (uint32_t y = 1970; y < t->year; y++) days += is_leap(y) ? 366u : 365u;
    for (uint32_t m = 1; m < t->month && m <= 12; m++) {
        days += mdays[m - 1];
        if (m == 2 && is_leap(t->year)) days++;
    }
    if (t->day > 0) days += (uint64_t)(t->day - 1);
    return days * 86400ULL + (uint64_t)t->hour * 3600ULL + (uint64_t)t->minute * 60ULL + (uint64_t)t->second;
}

uint32_t pcspk64_pit_divisor(uint32_t freq_hz) {
    if (freq_hz == 0) return 0;
    return 1193180u / freq_hz;
}
