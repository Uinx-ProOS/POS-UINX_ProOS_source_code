#include <string.h>
#include "pas.h"
#include "symtab.h"

typedef struct {
    char name[64];
    uint32_t addr;
} Label;

static Label labels[MAX_LABELS];
static int label_count = 0;

void sym_reset(void) { label_count = 0; }

void sym_add(const char *name, uint32_t addr) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) die("duplicate label");
    }
    if (label_count >= MAX_LABELS) die("too many labels");
    strncpy(labels[label_count].name, name, 63);
    labels[label_count].name[63] = '\0';
    labels[label_count].addr = addr;
    label_count++;
}

int sym_find(const char *name, uint32_t *out_addr) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) {
            *out_addr = labels[i].addr;
            return 1;
        }
    }
    return 0;
}

int sym_count(void) { return label_count; }

int sym_get(int idx, const char **out_name, uint32_t *out_addr) {
    if (idx < 0 || idx >= label_count) return 0;
    *out_name = labels[idx].name;
    *out_addr = labels[idx].addr;
    return 1;
}
