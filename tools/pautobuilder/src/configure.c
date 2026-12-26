#include <stdio.h>
#include <stdlib.h>
#include "pab.h"

int pab_configure(const char *dir, const char *target) {
    int has_pcc = (system("command -v pcc >/dev/null 2>&1") == 0);
    int has_pas = (system("command -v pas >/dev/null 2>&1") == 0);
    int has_pmake = (system("command -v pmake >/dev/null 2>&1") == 0);
    int has_pld = (system("command -v pld >/dev/null 2>&1") == 0);
    int has_ppy3 = (system("command -v ppy3 >/dev/null 2>&1") == 0);
    printf("checking for pcc... %s\nchecking for pas... %s\nchecking for pmake... %s\nchecking for pld... %s\nchecking for ppy3... %s\nchecking target... %s\n",
           has_pcc ? "yes" : "no", has_pas ? "yes" : "no", has_pmake ? "yes" : "no", has_pld ? "yes" : "no", has_ppy3 ? "yes" : "no", target);
    char p[512];
    snprintf(p, sizeof(p), "%s/config.h", dir);
    FILE *h = fopen(p, "w");
    if (h) {
        fprintf(h, "#ifndef _PROOS_CONFIG_H\n#define _PROOS_CONFIG_H\n#define HAVE_PCC %d\n#define HAVE_PAS %d\n#define HAVE_PMAKE %d\n#define HAVE_PLD %d\n#define HAVE_PPY3 %d\n#define TARGET_NAME \"%s\"\n#endif\n",
                has_pcc, has_pas, has_pmake, has_pld, has_ppy3, target);
        fclose(h);
    }
    snprintf(p, sizeof(p), "%s/config.mk", dir);
    FILE *mk = fopen(p, "w");
    if (mk) {
        fprintf(mk, "CC = pcc\nAS = pas\nLD = pld\nMAKE = pmake\nPY = ppy3\nTARGET = %s\n", target);
        fclose(mk);
    }
    printf("configure: generated %s/config.h and %s/config.mk\n", dir, dir);
    return (has_pcc && has_pas) ? 0 : 1;
}
