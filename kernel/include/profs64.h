#ifndef _PROEL_PROFS64_H
#define _PROEL_PROFS64_H
#include <stdint.h>

#define PROFS_MAGIC       0x53465250u /* "PRFS" */
#define PROFS_VERSION     1u
#define PROFS_MAX_FILES   32
#define PROFS_NAME_MAX    32
#define PROFS_FILE_DATA   512

typedef struct __attribute__((packed)) {
    uint32_t magic;
    uint32_t version;
    uint32_t file_count;
    uint32_t total_sectors;
    uint8_t  pad[496];
} ProfsSuper;

typedef struct __attribute__((packed)) {
    char     name[PROFS_NAME_MAX];
    uint32_t size;
    uint32_t used;
    uint32_t start_lba;
    uint32_t sectors;
    uint8_t  pad[16];
} ProfsInode;

int profs64_mount(void);
int profs64_format(void);
int profs64_create(const char *name, const void *data, uint32_t len);
int profs64_read(const char *name, void *out_buf, uint32_t max_len);
int profs64_unlink(const char *name);
int profs64_list(void (*cb)(const char *name, uint32_t size));

#endif
