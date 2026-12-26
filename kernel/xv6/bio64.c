#include "xv6/bio64.h"
#include <string.h>

void bio64_init(bio_cache_t *bc, const bio_disk_ops_t *ops) {
    memset(bc, 0, sizeof(*bc));
    spinlock64_init(&bc->lock, "bcache");
    if (ops) bc->disk = *ops;
    bc->head.prev = &bc->head;
    bc->head.next = &bc->head;
    for (int i = 0; i < BIO_NBUF; i++) {
        bio_buf_t *b = &bc->buf[i];
        b->next = bc->head.next;
        b->prev = &bc->head;
        bc->head.next->prev = b;
        bc->head.next = b;
    }
}

bio_buf_t *bio64_get(bio_cache_t *bc, uint32_t dev, uint32_t blockno) {
    spinlock64_acquire(&bc->lock);
    for (bio_buf_t *b = bc->head.next; b != &bc->head; b = b->next) {
        if ((b->flags & B_VALID) && b->dev == dev && b->blockno == blockno) {
            b->refcnt++;
            bc->hits++;
            spinlock64_release(&bc->lock);
            return b;
        }
    }
    for (bio_buf_t *b = bc->head.prev; b != &bc->head; b = b->prev) {
        if (b->refcnt == 0 && !(b->flags & B_DIRTY)) {
            b->dev = dev;
            b->blockno = blockno;
            b->flags = 0;
            b->refcnt = 1;
            bc->misses++;
            spinlock64_release(&bc->lock);
            return b;
        }
    }
    for (bio_buf_t *b = bc->head.prev; b != &bc->head; b = b->prev) {
        if (b->refcnt == 0) {
            if ((b->flags & B_DIRTY) && bc->disk.write_block) {
                bc->disk.write_block(bc->disk.ctx, b->dev, b->blockno, b->data);
                bc->writes++;
            }
            b->dev = dev;
            b->blockno = blockno;
            b->flags = 0;
            b->refcnt = 1;
            bc->misses++;
            spinlock64_release(&bc->lock);
            return b;
        }
    }
    spinlock64_release(&bc->lock);
    return 0;
}

bio_buf_t *bio64_read(bio_cache_t *bc, uint32_t dev, uint32_t blockno) {
    bio_buf_t *b = bio64_get(bc, dev, blockno);
    if (!b) return 0;
    if (!(b->flags & B_VALID)) {
        if (bc->disk.read_block) {
            if (bc->disk.read_block(bc->disk.ctx, dev, blockno, b->data) != 0) {
                bio64_relse(bc, b);
                return 0;
            }
        }
        b->flags |= B_VALID;
    }
    return b;
}

int bio64_write(bio_cache_t *bc, bio_buf_t *b) {
    if (!bc || !b) return -1;
    b->flags |= (B_VALID | B_DIRTY);
    if (bc->disk.write_block) {
        int rc = bc->disk.write_block(bc->disk.ctx, b->dev, b->blockno, b->data);
        if (rc == 0) {
            b->flags &= ~B_DIRTY;
            bc->writes++;
        }
        return rc;
    }
    return 0;
}

void bio64_relse(bio_cache_t *bc, bio_buf_t *b) {
    if (!bc || !b) return;
    spinlock64_acquire(&bc->lock);
    if (b->refcnt > 0) b->refcnt--;
    if (b->refcnt == 0) {
        b->next->prev = b->prev;
        b->prev->next = b->next;
        b->next = bc->head.next;
        b->prev = &bc->head;
        bc->head.next->prev = b;
        bc->head.next = b;
    }
    spinlock64_release(&bc->lock);
}

void bio64_sync_all(bio_cache_t *bc) {
    if (!bc || !bc->disk.write_block) return;
    spinlock64_acquire(&bc->lock);
    for (int i = 0; i < BIO_NBUF; i++) {
        bio_buf_t *b = &bc->buf[i];
        if ((b->flags & B_DIRTY) && (b->flags & B_VALID)) {
            bc->disk.write_block(bc->disk.ctx, b->dev, b->blockno, b->data);
            b->flags &= ~B_DIRTY;
            bc->writes++;
        }
    }
    spinlock64_release(&bc->lock);
}
