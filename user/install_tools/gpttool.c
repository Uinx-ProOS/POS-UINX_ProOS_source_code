/*
 * ProOS gpttool - GPT Partition Utility
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#include "pro_gpt.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t parse_size_sectors(const char *s) {
    if (!s || strcmp(s, "max") == 0) return 0ULL;
    char *end = NULL;
    unsigned long long val = strtoull(s, &end, 10);
    if (end && (*end == 'M' || *end == 'm')) return (uint64_t)val * 2048ULL;
    if (end && (*end == 'G' || *end == 'g')) return (uint64_t)val * 2097152ULL;
    return (uint64_t)val;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage:\n");
        printf("  gpttool init   <disk> [--size-mb N]\n");
        printf("  gpttool add    <disk> --type <esp|root|swap> --start <LBA> --size <N[M|G]|max> --label <name>\n");
        printf("  gpttool verify <disk>\n");
        printf("  gpttool list   <disk>\n");
        return 2;
    }
    const char *cmd = argv[1];
    const char *disk = argv[2];

    if (strcmp(cmd, "init") == 0) {
        uint64_t sectors = pro_disk_sectors(disk);
        for (int i = 3; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--size-mb") == 0) {
                sectors = (uint64_t)strtoull(argv[++i], NULL, 10) * 2048ULL;
            }
        }
        if (pro_gpt_init(disk, sectors) != 0) {
            fprintf(stderr, "gpttool: init failed on %s\n", disk);
            return 1;
        }
        printf("gpttool: initialized GPT on %s (%llu sectors)\n", disk, (unsigned long long)sectors);
        return 0;
    }

    if (strcmp(cmd, "add") == 0) {
        const uint8_t *tguid = PRO_GUID_ROOT;
        uint64_t start = 2048ULL, sz_sec = 0ULL;
        const char *label = "ProOS-Part";
        for (int i = 3; i + 1 < argc; i++) {
            if (strcmp(argv[i], "--type") == 0) {
                const char *t = argv[++i];
                if (strcmp(t, "esp") == 0) tguid = PRO_GUID_ESP;
                else if (strcmp(t, "swap") == 0) tguid = PRO_GUID_SWAP;
                else tguid = PRO_GUID_ROOT;
            } else if (strcmp(argv[i], "--start") == 0) {
                start = (uint64_t)strtoull(argv[++i], NULL, 10);
            } else if (strcmp(argv[i], "--size") == 0) {
                sz_sec = parse_size_sectors(argv[++i]);
            } else if (strcmp(argv[i], "--label") == 0) {
                label = argv[++i];
            }
        }
        uint64_t last = (sz_sec == 0ULL) ? 0ULL : (start + sz_sec - 1ULL);
        if (pro_gpt_add_part(disk, tguid, start, last, label) != 0) {
            fprintf(stderr, "gpttool: add partition failed on %s\n", disk);
            return 1;
        }
        printf("gpttool: added partition '%s' starting at LBA %llu\n", label, (unsigned long long)start);
        return 0;
    }

    if (strcmp(cmd, "verify") == 0) {
        pro_gpt_header_t hdr;
        if (pro_gpt_verify(disk, &hdr) != 0) {
            fprintf(stderr, "gpttool: GPT verify FAILED on %s\n", disk);
            return 1;
        }
        printf("gpttool: GPT verify OK (crc32=0x%08X, backup_lba=%llu)\n",
               hdr.header_crc32, (unsigned long long)hdr.backup_lba);
        return 0;
    }

    if (strcmp(cmd, "list") == 0) {
        return pro_gpt_list(disk) == 0 ? 0 : 1;
    }

    fprintf(stderr, "gpttool: unknown command '%s'\n", cmd);
    return 2;
}
