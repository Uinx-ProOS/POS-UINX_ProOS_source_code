#ifndef PROOS_LIBPRO_PCSV_H
#define PROOS_LIBPRO_PCSV_H

#include <stddef.h>

int pcsv_split_line(const char *line, char fields[][64], int max_fields);

#endif
