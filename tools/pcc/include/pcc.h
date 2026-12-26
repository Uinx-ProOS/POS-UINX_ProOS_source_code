#ifndef PCC_H
#define PCC_H

#include <stdio.h>
#include <stdlib.h>

void die(int line, const char *msg);
char *read_entire_file(const char *path);

#endif
