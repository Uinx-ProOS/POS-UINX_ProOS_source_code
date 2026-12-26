#ifndef PROOS_TC_LEXER64_H
#define PROOS_TC_LEXER64_H

#include <stdint.h>

typedef enum {
    TOK64_EOF = 0,
    TOK64_IDENT,
    TOK64_INT,
    TOK64_STR,
    TOK64_PLUS,
    TOK64_MINUS,
    TOK64_STAR,
    TOK64_SLASH,
    TOK64_EQ,
    TOK64_SEMI,
    TOK64_LPAREN,
    TOK64_RPAREN,
    TOK64_LBRACE,
    TOK64_RBRACE,
    TOK64_COMMA,
    TOK64_OTHER
} tok64_kind_t;

typedef struct {
    tok64_kind_t kind;
    char         text[48];
    int64_t      ival;
    uint32_t     line;
} tok64_t;

typedef struct {
    const char *src;
    uint32_t    pos;
    uint32_t    line;
} lex64_t;

void lex64_init(lex64_t *l, const char *src);
int  lex64_next(lex64_t *l, tok64_t *out);

#endif
