#include "xv6/log64.h"
#include <string.h>

static void write_head(log64_t *lg) {
    bio_buf_t *b = bio64_read(lg->bc, lg->dev, lg->start);
    if (!b) return;
    memset(b->data, 0, BIO_BSIZE);
    memcpy(b->data, &lg->lh, sizeof(lg->lh));
    bio64_write(lg->bc, b);
    bio64_relse(lg->bc, b);
}

static void read_head(log64_t *lg) {
    bio_buf_t *b = bio64_read(lg->bc, lg->dev, lg->start);
    if (!b) return;
    memcpy(&lg->lh, b->data, sizeof(lg->lh));
    bio64_relse(lg->bc, b);
}

static void install_trans(log64_t *lg) {
    for (int tail = 0; tail < lg->lh.n && tail < LOG64_MAX_BLOCKS; tail++) {
        bio_buf_t *lbuf = bio64_read(lg->bc, lg->dev, lg->start + 1u + (uint32_t)tail);
        bio_buf_t *dbuf = bio64_read(lg->bc, lg->dev, lg->lh.block[tail]);
        if (lbuf && dbuf) {
            memcpy(dbuf->data, lbuf->data, BIO_BSIZE);
            bio64_write(lg->bc, dbuf);
        }
        if (lbuf) bio64_relse(lg->bc, lbuf);
        if (dbuf) bio64_relse(lg->bc, dbuf);
    }
}

static void write_log(log64_t *lg) {
    for (int tail = 0; tail < lg->lh.n && tail < LOG64_MAX_BLOCKS; tail++) {
        bio_buf_t *to = bio64_read(lg->bc, lg->dev, lg->start + 1u + (uint32_t)tail);
        bio_buf_t *from = bio64_read(lg->bc, lg->dev, lg->lh.block[tail]);
        if (to && from) {
            memcpy(to->data, from->data, BIO_BSIZE);
            bio64_write(lg->bc, to);
        }
        if (to) bio64_relse(lg->bc, to);
        if (from) bio64_relse(lg->bc, from);
    }
}

static void commit(log64_t *lg) {
    if (lg->lh.n > 0) {
        write_log(lg);
        write_head(lg);
        install_trans(lg);
        lg->lh.n = 0;
        write_head(lg);
        lg->commits++;
    }
}

void log64_init(log64_t *lg, bio_cache_t *bc, uint32_t dev, uint32_t log_start, uint32_t log_size) {
    memset(lg, 0, sizeof(*lg));
    spinlock64_init(&lg->lock, "log64");
    lg->bc = bc;
    lg->dev = dev;
    lg->start = log_start;
    lg->size = log_size;
}

int log64_recover(log64_t *lg) {
    read_head(lg);
    int replayed = 0;
    if (lg->lh.n > 0 && lg->lh.n <= LOG64_MAX_BLOCKS) {
        install_trans(lg);
        replayed = lg->lh.n;
        lg->replays += (uint64_t)replayed;
    }
    lg->lh.n = 0;
    write_head(lg);
    return replayed;
}

void log64_begin_op(log64_t *lg) {
    spinlock64_acquire(&lg->lock);
    lg->outstanding++;
    spinlock64_release(&lg->lock);
}

int log64_write(log64_t *lg, bio_buf_t *b) {
    if (!lg || !b) return -1;
    spinlock64_acquire(&lg->lock);
    for (int i = 0; i < lg->lh.n; i++) {
        if (lg->lh.block[i] == b->blockno) {
            b->flags |= B_DIRTY;
            spinlock64_release(&lg->lock);
            return 0;
        }
    }
    if (lg->lh.n >= LOG64_MAX_BLOCKS || (uint32_t)lg->lh.n + 1u >= lg->size) {
        spinlock64_release(&lg->lock);
        return -2;
    }
    lg->lh.block[lg->lh.n++] = b->blockno;
    b->flags |= B_DIRTY;
    spinlock64_release(&lg->lock);
    return 0;
}

void log64_end_op(log64_t *lg) {
    int do_commit = 0;
    spinlock64_acquire(&lg->lock);
    if (lg->outstanding > 0) lg->outstanding--;
    if (lg->outstanding == 0 && !lg->committing) {
        lg->committing = 1;
        do_commit = 1;
    }
    spinlock64_release(&lg->lock);

    if (do_commit) {
        commit(lg);
        spinlock64_acquire(&lg->lock);
        lg->committing = 0;
        spinlock64_release(&lg->lock);
    }
}
