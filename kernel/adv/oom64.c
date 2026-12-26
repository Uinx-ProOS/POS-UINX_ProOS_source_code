#include "adv/oom64.h"

int oom64_score(const oom64_cand_t *c, uint64_t total_pages) {
    if (!c || total_pages == 0 || c->oom_score_adj <= -1000) return 0;
    int64_t base = (int64_t)((c->rss_pages * 1000ULL) / total_pages);
    if (c->is_root) base -= 30;
    base += c->oom_score_adj;
    if (base < 1) base = 1;
    if (base > 1000) base = 1000;
    return (int)base;
}

int oom64_pick_victim(const oom64_cand_t *list, int count, uint64_t total_pages) {
    if (!list || count <= 0) return -1;
    int best_pid = -1;
    int best_sc = 0;
    for (int i = 0; i < count; i++) {
        int sc = oom64_score(&list[i], total_pages);
        if (sc > best_sc) {
            best_sc = sc;
            best_pid = list[i].pid;
        }
    }
    return best_pid;
}
