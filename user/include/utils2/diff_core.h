#ifndef PROOS_UTILS2_DIFF_CORE_H
#define PROOS_UTILS2_DIFF_CORE_H

int diff_lcs_len(const char **a, int na, const char **b, int nb);
int diff_count_edits(const char **a, int na, const char **b, int nb);

#endif
