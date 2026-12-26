#include "../../include/kernel64.h"
#include "../../include/paging64.h"
#include "../../include/io64.h"

static uint64_t *kernel_pml4 = (uint64_t *)0;

static uint64_t *ensure_table(uint64_t *table, uint64_t idx, uint64_t flags) {
    if (table[idx] & PTE_PRESENT) {
        return (uint64_t *)(uintptr_t)(table[idx] & PTE_ADDR_MASK);
    }
    uint64_t frame = pmm64_alloc_frame();
    if (!frame) return (uint64_t *)0;
    uint64_t *sub = (uint64_t *)(uintptr_t)frame;
    for (uint64_t i = 0; i < 512; i++) sub[i] = 0;
    table[idx] = (frame & PTE_ADDR_MASK) | PTE_PRESENT | PTE_WRITABLE | (flags & PTE_USER);
    return sub;
}

void vmm64_init(void) {
    kernel_pml4 = (uint64_t *)(uintptr_t)(read_cr3() & PTE_ADDR_MASK);
}

int vmm64_map_page(uint64_t virt, uint64_t phys, uint64_t flags) {
    if (!kernel_pml4) vmm64_init();
    uint64_t i4 = (virt >> 39) & 0x1FFu;
    uint64_t i3 = (virt >> 30) & 0x1FFu;
    uint64_t i2 = (virt >> 21) & 0x1FFu;
    uint64_t i1 = (virt >> 12) & 0x1FFu;

    uint64_t *pdpt = ensure_table(kernel_pml4, i4, flags);
    if (!pdpt) return -1;
    uint64_t *pd = ensure_table(pdpt, i3, flags);
    if (!pd) return -1;
    uint64_t *pt = ensure_table(pd, i2, flags);
    if (!pt) return -1;

    pt[i1] = (phys & PTE_ADDR_MASK) | flags | PTE_PRESENT;
    invlpg(virt);
    return 0;
}

int vmm64_unmap_page(uint64_t virt) {
    if (!kernel_pml4) return -1;
    uint64_t i4 = (virt >> 39) & 0x1FFu;
    uint64_t i3 = (virt >> 30) & 0x1FFu;
    uint64_t i2 = (virt >> 21) & 0x1FFu;
    uint64_t i1 = (virt >> 12) & 0x1FFu;
    if (!(kernel_pml4[i4] & PTE_PRESENT)) return -1;
    uint64_t *pdpt = (uint64_t *)(uintptr_t)(kernel_pml4[i4] & PTE_ADDR_MASK);
    if (!(pdpt[i3] & PTE_PRESENT)) return -1;
    uint64_t *pd = (uint64_t *)(uintptr_t)(pdpt[i3] & PTE_ADDR_MASK);
    if (!(pd[i2] & PTE_PRESENT) || (pd[i2] & PTE_HUGE)) return -1;
    uint64_t *pt = (uint64_t *)(uintptr_t)(pd[i2] & PTE_ADDR_MASK);
    pt[i1] = 0;
    invlpg(virt);
    return 0;
}

uint64_t vmm64_virt_to_phys(uint64_t virt) {
    if (!kernel_pml4) return 0;
    uint64_t i4 = (virt >> 39) & 0x1FFu;
    uint64_t i3 = (virt >> 30) & 0x1FFu;
    uint64_t i2 = (virt >> 21) & 0x1FFu;
    uint64_t i1 = (virt >> 12) & 0x1FFu;
    if (!(kernel_pml4[i4] & PTE_PRESENT)) return 0;
    uint64_t *pdpt = (uint64_t *)(uintptr_t)(kernel_pml4[i4] & PTE_ADDR_MASK);
    if (!(pdpt[i3] & PTE_PRESENT)) return 0;
    uint64_t *pd = (uint64_t *)(uintptr_t)(pdpt[i3] & PTE_ADDR_MASK);
    if (!(pd[i2] & PTE_PRESENT)) return 0;
    if (pd[i2] & PTE_HUGE) return (pd[i2] & PTE_ADDR_MASK) + (virt & (PAGE_SIZE_2M - 1));
    uint64_t *pt = (uint64_t *)(uintptr_t)(pd[i2] & PTE_ADDR_MASK);
    if (!(pt[i1] & PTE_PRESENT)) return 0;
    return (pt[i1] & PTE_ADDR_MASK) + (virt & (PAGE_SIZE_4K - 1));
}
