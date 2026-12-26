#ifndef PROOS_HTTP_PARSE_H
#define PROOS_HTTP_PARSE_H

#include <stdint.h>

typedef struct {
    char     method[12];
    char     path[128];
    int      status_code;
    int32_t  content_length;
    uint32_t body_offset;
} http_msg_t;

int http_parse_request(const char *raw, uint32_t len, http_msg_t *out);
int http_parse_response(const char *raw, uint32_t len, http_msg_t *out);

#endif
