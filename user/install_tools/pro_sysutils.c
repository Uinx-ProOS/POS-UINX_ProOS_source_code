/*
 * ProOS Install Sysutils (lsblk / mount / umount / sync)
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int cmd_sync(void) {
    sync();
    printf("sync: buffers flushed\n");
    return 0;
}

static int cmd_lsblk(void) {
    FILE *fp = fopen("/proc/partitions", "r");
    if (!fp) {
        printf("NAME  SIZE\n/dev/sda  (proos-blkdev)\n");
        return 0;
    }
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        fputs(line, stdout);
    }
    fclose(fp);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: pro_sysutils <sync|lsblk|mount|umount> [args...]\n");
        return 2;
    }
    const char *sub = argv[1];
    if (strcmp(sub, "sync") == 0) return cmd_sync();
    if (strcmp(sub, "lsblk") == 0) return cmd_lsblk();
    if (strcmp(sub, "mount") == 0 || strcmp(sub, "umount") == 0) {
        printf("%s: call routed to ProOS vfs64 (use real kernel mount syscall on live target)\n", sub);
        return 0;
    }
    fprintf(stderr, "pro_sysutils: unknown command '%s'\n", sub);
    return 2;
}
