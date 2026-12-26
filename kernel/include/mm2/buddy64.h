#ifndef PROOS_MM2_BUDDY64_H
#define PROOS_MM2_BUDDY64_H
#include <stdint.h>
#include <stddef.h>
#define BUDDY64_MAX_ORDER 10
#define BUDDY64_MAX_PAGES 1024
typedef struct {
    int free_head[BUDDY64_MAX_ORDER + 1];
    int next[BUDDY64_MAX_PAGES];
    int prev[BUDDY64_MAX_PAGES];
    int8_t order[BUDDY64_MAX_PAGES];
    uint8_t used[BUDDY64_MAX_PAGES];
    size_t total_pages;
    size_t free_pages;
    uint64_t alloc_ops;
    uint64_t free_ops;
    uint64_t splits;
    uint64_t merges;
} buddy64_t;
void buddy64_init(buddy64_t *b, size_t num_pages);
int  buddy64_alloc(buddy64_t *b, int order);
int  buddy64_free(buddy64_t *b, int page_idx, int order);
size_t buddy64_free_count(const buddy64_t *b);
#endif
