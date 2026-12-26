#ifndef PROOS_NET2_NTP64_H
#define PROOS_NET2_NTP64_H

#include <stdint.h>

#define NTP_UNIX_EPOCH_DELTA 2208988800ULL

int      ntp64_build_request(uint8_t pkt[48]);
uint64_t ntp64_to_unix_secs(uint32_t ntp_secs);
uint32_t ntp64_from_unix_secs(uint64_t unix_secs);
int      ntp64_parse_tx_secs(const uint8_t pkt[48], uint64_t *out_unix_secs);

#endif
