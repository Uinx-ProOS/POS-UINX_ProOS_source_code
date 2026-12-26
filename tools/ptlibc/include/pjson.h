#ifndef _PTLIBC_PJSON_H
#define _PTLIBC_PJSON_H

typedef enum {
    JTOK_EOF = 0, JTOK_LBRACE, JTOK_RBRACE, JTOK_LBRACKET, JTOK_RBRACKET,
    JTOK_COLON, JTOK_COMMA, JTOK_STRING, JTOK_NUMBER, JTOK_TRUE, JTOK_FALSE,
    JTOK_NULL, JTOK_ERROR
} jtok_t;

int pjson_count_tokens(const char *json);

#endif
