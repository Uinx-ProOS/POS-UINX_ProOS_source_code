#ifndef _PTLIBC_PGETOPT_H
#define _PTLIBC_PGETOPT_H

typedef struct {
    int         optind;
    const char *optarg;
    int         optopt;
} pgetopt_t;

void pgetopt_init(pgetopt_t *g);
int  pgetopt_next(pgetopt_t *g, int argc, char *const argv[], const char *optstring);

#endif
