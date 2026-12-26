#ifndef PROOS_LIBPRO_PTOML_H
#define PROOS_LIBPRO_PTOML_H

#define PTOML_MAX 32

typedef struct {
    char section[24];
    char key[24];
    char value[48];
} ptoml_kv_t;

typedef struct {
    ptoml_kv_t items[PTOML_MAX];
    int        count;
} ptoml_doc_t;

int ptoml_parse(ptoml_doc_t *doc, const char *text);
const char *ptoml_get(const ptoml_doc_t *doc, const char *section, const char *key);

#endif
