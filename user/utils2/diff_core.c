#include "utils2/diff_core.h"
#include <string.h>

int diff_lcs_len(const char **a, int na, const char **b, int nb) {
    if (!a || !b || na <= 0 || nb <= 0 || na > 32 || nb > 32) return 0;
    int dp[33][33];
    memset(dp, 0, sizeof(dp));
    for (int i = 1; i <= na; i++) {
        for (int j = 1; j <= nb; j++) {
            if (strcmp(a[i - 1], b[j - 1]) == 0) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = dp[i - 1][j] > dp[i][j - 1] ? dp[i - 1][j] : dp[i][j - 1];
        }
    }
    return dp[na][nb];
}

int diff_count_edits(const char **a, int na, const char **b, int nb) {
    int lcs = diff_lcs_len(a, na, b, nb);
    return (na - lcs) + (nb - lcs);
}
