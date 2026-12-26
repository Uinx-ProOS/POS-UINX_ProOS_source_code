#include "sysd/pkg64.h"
#include <string.h>

void pkg64_init(pkg64_db_t *db) {
    if (!db) return;
    memset(db, 0, sizeof(*db));
}

int pkg64_add(pkg64_db_t *db, const char *name, uint32_t maj, uint32_t min, uint32_t pat, int dep_id) {
    if (!db || !name || db->count >= PKG64_MAX) return -1;
    int id = db->count++;
    pkg64_t *p = &db->pkgs[id];
    memset(p, 0, sizeof(*p));
    p->major = maj; p->minor = min; p->patch = pat;
    p->dep_id = dep_id;
    size_t n = strlen(name);
    if (n >= sizeof(p->name)) n = sizeof(p->name) - 1u;
    memcpy(p->name, name, n);
    p->name[n] = '\0';
    return id;
}

int pkg64_install(pkg64_db_t *db, int id) {
    if (!db || id < 0 || id >= db->count) return -1;
    pkg64_t *p = &db->pkgs[id];
    if (p->installed) return 0;
    if (p->dep_id >= 0 && pkg64_install(db, p->dep_id) != 0) return -1;
    p->installed = 1;
    return 0;
}

int pkg64_count_installed(const pkg64_db_t *db) {
    if (!db) return 0;
    int c = 0;
    for (int i = 0; i < db->count; i++) if (db->pkgs[i].installed) c++;
    return c;
}
