#include "../include/kernel64.h"
#include "../include/paging64.h"

#define PMM64_MAX_FRAMES (512ULL * 1024ULL / 4ULL) /* up to 512 MiB bitmap */
static uint64_t bitmap[PMM64_MAX_FRAMES / 64];
static uint64_t total_frames = 0;
static uint64_t free_frames = 0;

static void b_set(uint64_t f) { bitmap[f / 64] |= (1ULL << (f % 64)); }
static void b_clr(uint64_t f) { bitmap[f / 64] &= ~(1ULL << (f % 64)); }
static int  b_tst(uint64_t f) { return (int)((bitmap[f / 64] >> (f % 64)) & 1ULL); }

void pmm64_init(uint64_t mem_bytes, uint64_t kernel_end) {
    total_frames = mem_bytes / PAGE_SIZE_4K;
    if (total_frames > PMM64_MAX_FRAMES) total_frames = PMM64_MAX_FRAMES;
    for (uint64_t i = 0; i < PMM64_MAX_FRAMES / 64; i++) bitmap[i] = 0;
    free_frames = total_frames;

    uint64_t reserved = (kernel_end + PAGE_SIZE_4K - 1) / PAGE_SIZE_4K;
    for (uint64_t i = 0; i < reserved && i < total_frames; i++) {
        b_set(i);
        free_frames--;
    }
}

uint64_t pmm64_alloc_frame(void) {
    for (uint64_t i = 0; i < total_frames; i++) {
        if (!b_tst(i)) {
            b_set(i);
            free_frames--;
            return i * PAGE_SIZE_4K;
        }
    }
    return 0;
}

void pmm64_free_frame(uint64_t addr) {
    uint64_t f = addr / PAGE_SIZE_4K;
    if (f < total_frames && b_tst(f)) {
        b_clr(f);
        free_frames++;
    }
}

uint64_t pmm64_free_count(void) { return free_frames; }
uint64_t pmm64_total_count(void) { return total_frames; }
