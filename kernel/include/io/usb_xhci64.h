#ifndef PROOS_IO_USB_XHCI64_H
#define PROOS_IO_USB_XHCI64_H
#include <stdint.h>
#include <stddef.h>
#define USB_XHCI64_MAX 64U
typedef struct {
    uint64_t id;
    uint64_t key;
    uint64_t value;
    uint64_t ts;
    uint32_t flags;
    uint32_t refcnt;
    uint8_t  valid;
    uint8_t  dirty;
    char     name[32];
} usb_xhci64_item_t;
typedef struct {
    usb_xhci64_item_t items[USB_XHCI64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} usb_xhci64_mgr_t;
/* xHCI command/event TRB queue */
void usb_xhci64_init(usb_xhci64_mgr_t *m);
int  usb_xhci64_insert(usb_xhci64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  usb_xhci64_lookup(usb_xhci64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  usb_xhci64_update(usb_xhci64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  usb_xhci64_remove(usb_xhci64_mgr_t *m, uint64_t key);
int  usb_xhci64_mark_dirty(usb_xhci64_mgr_t *m, uint64_t key);
size_t usb_xhci64_flush_dirty(usb_xhci64_mgr_t *m);
size_t usb_xhci64_gc_oldest(usb_xhci64_mgr_t *m, size_t max_evict);
size_t usb_xhci64_active_count(const usb_xhci64_mgr_t *m);
int  usb_xhci64_validate(const usb_xhci64_mgr_t *m);
#endif
