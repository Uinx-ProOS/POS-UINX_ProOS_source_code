#include <stdio.h>
#include "pab.h"

int pab_automake(const char *dir, const char *target) {
    char p[512]; snprintf(p, sizeof(p), "%s/ProOS.pmk", dir);
    FILE *f = fopen(p, "w"); if (!f) return 1;
    fprintf(f, "PCC = pcc\nPAS = pas\nPAB = pautobuilder\nTARGET = %s\n\n.PHONY: all clean\n\nall:\n\t$(PAB) . --target=$(TARGET)\n\nclean:\n\t$(PAB) . --clean\n", target);
    fclose(f);
    printf("automake: generated %s\n", p);
    return 0;
}
