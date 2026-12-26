#ifndef PROOS_NET_SOCKET_H
#define PROOS_NET_SOCKET_H

#include <stdint.h>

#define AF_INET     2
#define SOCK_STREAM 1
#define SOCK_DGRAM  2

#define MAX_KSOCKETS 16

void ksocket_init(void);
int  ksocket(int domain, int type, int proto);
int  kbind(int fd, uint32_t ip_ho, uint16_t port);
int  klisten(int fd, int backlog);
int  kconnect(int fd, uint32_t ip_ho, uint16_t port);
int  ksend(int fd, const void *buf, uint16_t len);
int  krecv(int fd, void *buf, uint16_t max_len);
int  kclose(int fd);

#endif
