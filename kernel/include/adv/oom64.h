#ifndef PROOS_ADV_OOM64_H
#define PROOS_ADV_OOM64_H

#include <stdint.h>

typedef struct {
    int      pid;
    uint64_t rss_pages;
    int      oom_score_adj; /* -1000..1000 */
    int      is_root;
} oom64_cand_t;

int oom64_score(const oom64_cand_t *c, uint64_t total_pages);
int oom64_pick_victim(const oom64_cand_t *list, int count, uint64_t total_pages);

#endif
