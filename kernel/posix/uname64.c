#include "posix/uname64.h"
#include <stdio.h>

void uname64_fill(puname64_t *u, const char *hostname) {
    snprintf(u->sysname, sizeof(u->sysname), "ProOS");
    snprintf(u->nodename, sizeof(u->nodename), "%s", hostname ? hostname : "proos");
    snprintf(u->release, sizeof(u->release), "1.0-rc3");
    snprintf(u->version, sizeof(u->version), "Proel x86_64 SMP GPL-3.0-or-later");
    snprintf(u->machine, sizeof(u->machine), "x86_64");
}
