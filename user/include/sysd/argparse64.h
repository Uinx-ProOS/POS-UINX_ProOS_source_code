#ifndef PROOS_SYSD_ARGPARSE64_H
#define PROOS_SYSD_ARGPARSE64_H

int argparse64_has_flag(int argc, const char **argv, const char *flag);
const char *argparse64_get_opt(int argc, const char **argv, const char *opt);

#endif
