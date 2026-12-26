#include "net2/ntp64.h"
#include <string.h>

int ntp64_build_request(uint8_t pkt[48]) {
    if (!pkt) return -1;
    memset(pkt, 0, 48);
    pkt[0] = 0x1Bu; /* LI=0, VN=3, Mode=3 (client) */
    return 48;
}

uint64_t ntp64_to_unix_secs(uint32_t ntp_secs) {
    if ((uint64_t)ntp_secs < NTP_UNIX_EPOCH_DELTA) return 0;
    return (uint64_t)ntp_secs - NTP_UNIX_EPOCH_DELTA;
}

uint32_t ntp64_from_unix_secs(uint64_t unix_secs) {
    return (uint32_t)(unix_secs + NTP_UNIX_EPOCH_DELTA);
}

int ntp64_parse_tx_secs(const uint8_t pkt[48], uint64_t *out_unix_secs) {
    if (!pkt || !out_unix_secs) return -1;
    uint32_t ntp_s = ((uint32_t)pkt[40] << 24) | ((uint32_t)pkt[41] << 16) |
                     ((uint32_t)pkt[42] << 8) | pkt[43];
    *out_unix_secs = ntp64_to_unix_secs(ntp_s);
    return 0;
}
