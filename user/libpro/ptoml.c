#include "libpro/ptoml.h"
#include "libpro/pstr.h"
#include <string.h>

int ptoml_parse(ptoml_doc_t *doc, const char *text) {
    if (!doc || !text) return -1;
    memset(doc, 0, sizeof(*doc));
    char cur_sec[24] = "";
    char line[128];
    const char *p = text;
    while (*p && doc->count < PTOML_MAX) {
        size_t n = 0;
        while (*p && *p != '\n' && n < sizeof(line) - 1u) line[n++] = *p++;
        if (*p == '\n') p++;
        line[n] = '\0';
        char *t = pstr_trim(line);
        if (!*t || *t == '#') continue;
        if (*t == '[') {
            char *end = strchr(t, ']');
            if (end) { *end = '\0'; pstr_copy(cur_sec, sizeof(cur_sec), pstr_trim(t + 1)); }
            continue;
        }
        char *eq = strchr(t, '=');
        if (!eq) continue;
        *eq = '\0';
        char *k = pstr_trim(t);
        char *v = pstr_trim(eq + 1);
        size_t vl = strlen(v);
        if (vl >= 2 && v[0] == '"' && v[vl - 1] == '"') { v[vl - 1] = '\0'; v++; }
        ptoml_kv_t *it = &doc->items[doc->count++];
        pstr_copy(it->section, sizeof(it->section), cur_sec);
        pstr_copy(it->key, sizeof(it->key), k);
        pstr_copy(it->value, sizeof(it->value), v);
    }
    return doc->count;
}

const char *ptoml_get(const ptoml_doc_t *doc, const char *section, const char *key) {
    if (!doc || !key) return NULL;
    const char *sec = section ? section : "";
    for (int i = 0; i < doc->count; i++) {
        if (strcmp(doc->items[i].section, sec) == 0 && strcmp(doc->items[i].key, key) == 0) {
            return doc->items[i].value;
        }
    }
    return NULL;
}
