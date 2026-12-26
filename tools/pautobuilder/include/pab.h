#ifndef PAB_H
#define PAB_H

int pab_has_ext(const char *n, const char *e);
int pab_exists(const char *p);
int pab_run_cmd(const char *cmd, int dry);
int pab_autoscan(const char *dir);
int pab_autoconf(const char *dir, const char *target);
int pab_automake(const char *dir, const char *target);
int pab_configure(const char *dir, const char *target);
int pab_build_dir(const char *dir, const char *target, const char *mode, int dry, int clean, int rec);

#endif
