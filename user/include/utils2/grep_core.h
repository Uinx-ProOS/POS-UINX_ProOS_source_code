#ifndef PROOS_UTILS2_GREP_CORE_H
#define PROOS_UTILS2_GREP_CORE_H

int grep_match_line(const char *line, const char *pattern, int icase);
int grep_count_lines(const char *text, const char *pattern, int icase);

#endif
