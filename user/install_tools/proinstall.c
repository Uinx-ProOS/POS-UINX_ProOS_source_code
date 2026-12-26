/*
 * ProOS proinstall - All-in-One Installer
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#include "pro_gpt.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int ensure_dir(const char *p) {
    return (mkdir(p, 0755) == 0 || errno == EEXIST) ? 0 : -1;
}

static int write_cfg_tree(const char *root, const char *label, const char *hostname) {
    char p[512];
    if (ensure_dir(root) != 0) return -1;
    snprintf(p, sizeof(p), "%s/boot", root); if (ensure_dir(p) != 0) return -1;
    snprintf(p, sizeof(p), "%s/boot/prboot", root); if (ensure_dir(p) != 0) return -1;
    snprintf(p, sizeof(p), "%s/etc", root); if (ensure_dir(p) != 0) return -1;

    snprintf(p, sizeof(p), "%s/boot/prboot/proboot.cfg", root);
    FILE *fp = fopen(p, "w");
    if (!fp) return -1;
    fprintf(fp, "default=proos\ntimeout=3\nkernel=/boot/proel.pelf\ncmdline=root=LABEL=%s console=tty0 rw\n", label);
    fclose(fp);

    snprintf(p, sizeof(p), "%s/etc/proos.cfg", root);
    fp = fopen(p, "w");
    if (!fp) return -1;
    fprintf(fp, "hostname=%s\ninit=/sbin/prinit\nshell=/bin/psh\nversion=0.9-rc1\n", hostname);
    fclose(fp);

    snprintf(p, sizeof(p), "%s/etc/fstab", root);
    fp = fopen(p, "w");
    if (!fp) return -1;
    fprintf(fp, "LABEL=%s / ext2 defaults 0 1\nLABEL=PROOS_EFI /boot/efi vfat defaults 0 2\n", label);
    fclose(fp);
    return 0;
}

static int run_selftest(void) {
    const char *img = "/tmp/proos_tools_selftest.img";
    const char *cfg = "/tmp/proos_tools_cfg";
    uint64_t total_sec = 262144ULL; /* 128 MiB */

    if (pro_gpt_init(img, total_sec) != 0) return 1;
    if (pro_gpt_add_part(img, PRO_GUID_ESP, 2048ULL, 67583ULL, "ProOS-ESP") != 0) return 1;
    if (pro_gpt_add_part(img, PRO_GUID_ROOT, 67584ULL, 0ULL, "ProOS-Root") != 0) return 1;

    pro_gpt_header_t hdr;
    if (pro_gpt_verify(img, &hdr) != 0) {
        remove(img);
        return 1;
    }
    if (write_cfg_tree(cfg, "ProOS-Root", "proos") != 0) {
        remove(img);
        return 1;
    }
    remove(img);
    printf("PROINSTALL_TOOLS_SELFTEST_OK (gpt_crc32=0x%08X, parts=2, cfg=OK)\n", hdr.header_crc32);
    return 0;
}

int main(int argc, char **argv) {
    const char *disk = NULL;
    const char *label = "ProOS-Root";
    const char *hostname = "proos";
    uint64_t size_mb = 256ULL;
    uint32_t esp_mb = 64U;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--selftest") == 0) return run_selftest();
        else if (strcmp(argv[i], "--disk") == 0 && i + 1 < argc) disk = argv[++i];
        else if (strcmp(argv[i], "--label") == 0 && i + 1 < argc) label = argv[++i];
        else if (strcmp(argv[i], "--hostname") == 0 && i + 1 < argc) hostname = argv[++i];
        else if (strcmp(argv[i], "--size-mb") == 0 && i + 1 < argc) size_mb = (uint64_t)strtoull(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--esp-mb") == 0 && i + 1 < argc) esp_mb = (uint32_t)strtoul(argv[++i], NULL, 10);
    }

    if (!disk) {
        printf("Usage: proinstall --selftest | --disk <path> [--size-mb N] [--esp-mb M] [--label L] [--hostname H]\n");
        return 2;
    }

    uint64_t total_sec = size_mb * 2048ULL;
    uint64_t esp_end = 2048ULL + (uint64_t)esp_mb * 2048ULL - 1ULL;
    if (pro_gpt_init(disk, total_sec) != 0 ||
        pro_gpt_add_part(disk, PRO_GUID_ESP, 2048ULL, esp_end, "ProOS-ESP") != 0 ||
        pro_gpt_add_part(disk, PRO_GUID_ROOT, esp_end + 1ULL, 0ULL, label) != 0) {
        fprintf(stderr, "proinstall: failed on %s\n", disk);
        return 1;
    }
    pro_gpt_header_t hdr;
    if (pro_gpt_verify(disk, &hdr) != 0) return 1;
    printf("proinstall: ready on %s (hostname=%s, label=%s, crc32=0x%08X)\n",
           disk, hostname, label, hdr.header_crc32);
    return 0;
}
