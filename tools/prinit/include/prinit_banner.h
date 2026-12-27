#define PROOS_FULL_NAME "professional operating system UINX distribution POS/UINX"
/*
 * ProOS Init (prinit) Welcome Banner
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#ifndef PROOS_PRINIT_BANNER_H
#define PROOS_PRINIT_BANNER_H

#include <stdio.h>

#define PROOS_INIT_LINE1 "Welcome to pro OS, it is UINX-like, you can run pcc, and more toolkit "
#define PROOS_INIT_LINE2 "Get to https://github.com/Uinx-ProOS/POS-UINX_ProOS_source_code for more information "
#define PROOS_PSH_PROMPT "psh $ "

static inline void prinit_print_welcome(void) {
    FILE *fp = fopen("/etc/proos_motd", "r");
    if (fp) {
        char buf[256];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
            fwrite(buf, 1, n, stdout);
        }
        fclose(fp);
        fflush(stdout);
        return;
    }
    puts(PROOS_INIT_LINE1);
    puts(PROOS_INIT_LINE2);
    fflush(stdout);
}

#endif /* PROOS_PRINIT_BANNER_H */
