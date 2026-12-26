#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "../include/plibc.h"

int main(void) {
    printf("=== libplibc %s (ABI %d check=%d) ===\n",
           plibc_version(), PLIBC_ABI_VERSION, plibc_abi_check(PLIBC_ABI_VERSION));
    const char *tmpd = getenv("TMPDIR"); if (!tmpd) tmpd = "/tmp";
    char tpath[512]; snprintf(tpath, sizeof(tpath), "%s/plibc_test.txt", tmpd);
    int fd = plibc_open(tpath, O_CREAT | O_RDWR | O_TRUNC, 0644);
    const char *msg = "Hello from Proel plibc 64-bit Library!";
    plibc_write(fd, msg, strlen(msg));
    lseek(fd, 0, SEEK_SET);
    char buf[128] = {0};
    ssize_t n = plibc_read(fd, buf, sizeof(buf) - 1);
    PlibcStat st; plibc_fstat(fd, &st);
    plibc_close(fd);
    printf("Read %zd bytes (stat.size=%llu, type=%u): %s\n",
           n, (unsigned long long)st.size, st.type, buf);

    int pf[2]; plibc_pipe(pf);
    pid_t p = plibc_fork();
    if (p == 0) {
        plibc_close(pf[0]);
        plibc_write(pf[1], "pipe-ok", 7);
        plibc_close(pf[1]);
        _exit(42);
    }
    plibc_close(pf[1]);
    char pbuf[16] = {0};
    plibc_read(pf[0], pbuf, sizeof(pbuf) - 1);
    plibc_close(pf[0]);
    int status = 0; plibc_waitpid(p, &status);
    printf("IPC pipe='%s' | child exit=%d\n", pbuf, (status >> 8) & 0xFF);

    char *m = (char *)plibc_mmap_anon(4096);
    if (m) {
        memcpy(m, "mmap-ok", 8);
        printf("MMAP: %s\n", m);
        plibc_munmap(m, 4096);
    }

    void *h = dlopen("./libplibc.so", RTLD_LAZY);
    if (h) {
        const char *(*ver)(void) = (const char *(*)(void))dlsym(h, "plibc_version");
        printf("dlopen OK -> version=%s\n", ver ? ver() : "?");
        dlclose(h);
    }
    return 0;
}
