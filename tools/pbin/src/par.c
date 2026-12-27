/* ProOS Native Static Archiver (par) — GNU GPL v3.0 (GPL-3.0-or-later)
 * Clean-room POSIX `ar` format reader/writer:
 *   par rcs libout.a obj1.o [obj2.o ...]
 *   par t   libout.a
 *   par x   libout.a
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AR_MAGIC "!<arch>\n"
#define AR_MAGIC_LEN 8
#define AR_HDR_LEN 60

static int write_ar_header(FILE *fp, const char *name, long size) {
    char hdr[AR_HDR_LEN];
    char short_name[17];
    const char *base = strrchr(name, '/');
    base = base ? base + 1 : name;

    memset(hdr, ' ', sizeof(hdr));
    snprintf(short_name, sizeof(short_name), "%.15s/", base);
    memcpy(hdr + 0, short_name, strlen(short_name));

    char num[24];
    snprintf(num, sizeof(num), "0");
    memcpy(hdr + 16, num, strlen(num));          /* mtime */
    memcpy(hdr + 28, num, strlen(num));          /* uid */
    memcpy(hdr + 34, num, strlen(num));          /* gid */
    memcpy(hdr + 40, "100644", 6);               /* mode */
    snprintf(num, sizeof(num), "%ld", size);
    size_t nlen = strlen(num);
    if (nlen > 10) return -1;
    memcpy(hdr + 48, num, nlen);                 /* size */
    hdr[58] = '`';
    hdr[59] = '\n';

    return fwrite(hdr, 1, AR_HDR_LEN, fp) == AR_HDR_LEN ? 0 : -1;
}

static int cmd_create(const char *archive, int count, char **files) {
    FILE *out = fopen(archive, "wb");
    if (!out) {
        fprintf(stderr, "par: cannot create %s\n", archive);
        return 1;
    }
    if (fwrite(AR_MAGIC, 1, AR_MAGIC_LEN, out) != AR_MAGIC_LEN) {
        fclose(out);
        return 1;
    }
    uint8_t buf[8192];
    for (int i = 0; i < count; i++) {
        FILE *in = fopen(files[i], "rb");
        if (!in) {
            fprintf(stderr, "par: cannot open %s\n", files[i]);
            fclose(out);
            return 1;
        }
        if (fseek(in, 0, SEEK_END) != 0) { fclose(in); fclose(out); return 1; }
        long sz = ftell(in);
        if (sz < 0) { fclose(in); fclose(out); return 1; }
        rewind(in);

        if (write_ar_header(out, files[i], sz) != 0) {
            fclose(in); fclose(out); return 1;
        }
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
            if (fwrite(buf, 1, n, out) != n) {
                fclose(in); fclose(out); return 1;
            }
        }
        fclose(in);
        if (sz & 1L) {
            fputc('\n', out);
        }
    }
    fclose(out);
    return 0;
}

static int parse_size_field(const char *field) {
    char tmp[11];
    memcpy(tmp, field, 10);
    tmp[10] = '\0';
    return atoi(tmp);
}

static void trim_ar_name(const char *field, char out[17]) {
    memcpy(out, field, 16);
    out[16] = '\0';
    for (int i = 15; i >= 0; i--) {
        if (out[i] == ' ' || out[i] == '/') out[i] = '\0';
        else break;
    }
}

static int cmd_list(const char *archive, int extract) {
    FILE *in = fopen(archive, "rb");
    if (!in) {
        fprintf(stderr, "par: cannot open %s\n", archive);
        return 1;
    }
    char magic[AR_MAGIC_LEN];
    if (fread(magic, 1, AR_MAGIC_LEN, in) != AR_MAGIC_LEN ||
        memcmp(magic, AR_MAGIC, AR_MAGIC_LEN) != 0) {
        fprintf(stderr, "par: %s is not a valid archive\n", archive);
        fclose(in);
        return 1;
    }
    char hdr[AR_HDR_LEN];
    uint8_t buf[8192];
    while (fread(hdr, 1, AR_HDR_LEN, in) == AR_HDR_LEN) {
        if (hdr[58] != '`' || hdr[59] != '\n') {
            fprintf(stderr, "par: corrupt header in %s\n", archive);
            fclose(in);
            return 1;
        }
        char name[17];
        trim_ar_name(hdr, name);
        long sz = parse_size_field(hdr + 48);
        if (sz < 0) { fclose(in); return 1; }
        if (!extract) {
            puts(name);
            if (fseek(in, sz + (sz & 1L), SEEK_CUR) != 0) { fclose(in); return 1; }
        } else {
            FILE *out = fopen(name, "wb");
            if (!out) { fclose(in); return 1; }
            long rem = sz;
            while (rem > 0) {
                size_t chunk = (rem > (long)sizeof(buf)) ? sizeof(buf) : (size_t)rem;
                if (fread(buf, 1, chunk, in) != chunk) {
                    fclose(out); fclose(in); return 1;
                }
                if (fwrite(buf, 1, chunk, out) != chunk) {
                    fclose(out); fclose(in); return 1;
                }
                rem -= (long)chunk;
            }
            fclose(out);
            if (sz & 1L) (void)fgetc(in);
        }
    }
    fclose(in);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2 || strcmp(argv[1], "--version") == 0) {
        puts("par (ProOS native archiver) 1.0-rc4 (GPL-3.0-or-later)");
        return argc < 2 ? 1 : 0;
    }
    if (argc < 3) {
        fprintf(stderr, "usage: par <rcs|t|x> <archive.a> [files...]\n");
        return 1;
    }
    if (strchr(argv[1], 'r') || strchr(argv[1], 'c')) {
        if (argc < 4) {
            fprintf(stderr, "par: no input files for %s\n", argv[2]);
            return 1;
        }
        return cmd_create(argv[2], argc - 3, argv + 3);
    }
    if (strcmp(argv[1], "t") == 0) return cmd_list(argv[2], 0);
    if (strcmp(argv[1], "x") == 0) return cmd_list(argv[2], 1);
    fprintf(stderr, "par: unsupported mode '%s'\n", argv[1]);
    return 1;
}
