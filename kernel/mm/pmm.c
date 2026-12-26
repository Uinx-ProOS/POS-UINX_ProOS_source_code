#include "../include/kernel.h"
#define PAGE_SIZE 4096
#define MAX_FRAMES (128 * 1024 / 4) /* 128 MB max bitmap */

static uint32_t bitmap[MAX_FRAMES / 32];
static uint32_t total_frames = 0;
static uint32_t free_frames = 0;

static void b_set(uint32_t f) { bitmap[f / 32] |= (1U << (f % 32)); }
static void b_clr(uint32_t f) { bitmap[f / 32] &= ~(1U << (f % 32)); }
static int  b_tst(uint32_t f) { return (bitmap[f / 32] >> (f % 32)) & 1U; }

void pmm_init(uint32_t mem_kb, uint32_t kernel_end) {
    total_frames = (mem_kb * 1024) / PAGE_SIZE;
    if (total_frames > MAX_FRAMES) total_frames = MAX_FRAMES;
    for (uint32_t i = 0; i < MAX_FRAMES / 32; i++) bitmap[i] = 0;
    free_frames = total_frames;
    uint32_t reserved_end = (kernel_end + PAGE_SIZE - 1) / PAGE_SIZE;
    for (uint32_t i = 0; i < reserved_end && i < total_frames; i++) {
        b_set(i); free_frames--;
    }
}
uint32_t pmm_alloc_frame(void) {
    for (uint32_t i = 0; i < total_frames; i++) {
        if (!b_tst(i)) { b_set(i); free_frames--; return i * PAGE_SIZE; }
    }
    return 0;
}
void pmm_free_frame(uint32_t addr) {
    uint32_t f = addr / PAGE_SIZE;
    if (f < total_frames && b_tst(f)) { b_clr(f); free_frames++; }
}
uint32_t pmm_free_count(void) { return free_frames; }
