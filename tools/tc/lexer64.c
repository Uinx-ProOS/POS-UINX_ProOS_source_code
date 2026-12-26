#include "tc/lexer64.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

void lex64_init(lex64_t *l, const char *src) {
    if (!l) return;
    l->src = src ? src : "";
    l->pos = 0;
    l->line = 1;
}

static void skip_ws(lex64_t *l) {
    while (l->src[l->pos]) {
        char c = l->src[l->pos];
        if (c == '\n') { l->line++; l->pos++; }
        else if (isspace((unsigned char)c)) { l->pos++; }
        else if (c == '/' && l->src[l->pos + 1] == '/') {
            while (l->src[l->pos] && l->src[l->pos] != '\n') l->pos++;
        } else break;
    }
}

int lex64_next(lex64_t *l, tok64_t *out) {
    if (!l || !out) return -1;
    memset(out, 0, sizeof(*out));
    skip_ws(l);
    out->line = l->line;
    char c = l->src[l->pos];
    if (!c) { out->kind = TOK64_EOF; return 0; }
    if (isalpha((unsigned char)c) || c == '_') {
        uint32_t n = 0;
        while ((isalnum((unsigned char)l->src[l->pos]) || l->src[l->pos] == '_')) {
            if (n + 1 < sizeof(out->text)) out->text[n++] = l->src[l->pos];
            l->pos++;
        }
        out->text[n] = '\0';
        out->kind = TOK64_IDENT;
        return 1;
    }
    if (isdigit((unsigned char)c)) {
        char *end = NULL;
        out->ival = strtoll(l->src + l->pos, &end, 0);
        uint32_t adv = (uint32_t)(end - (l->src + l->pos));
        uint32_t cp = adv < sizeof(out->text) - 1 ? adv : sizeof(out->text) - 1;
        memcpy(out->text, l->src + l->pos, cp);
        out->text[cp] = '\0';
        l->pos += adv ? adv : 1;
        out->kind = TOK64_INT;
        return 1;
    }
    if (c == '"') {
        l->pos++;
        uint32_t n = 0;
        while (l->src[l->pos] && l->src[l->pos] != '"') {
            if (n + 1 < sizeof(out->text)) out->text[n++] = l->src[l->pos];
            l->pos++;
        }
        if (l->src[l->pos] == '"') l->pos++;
        out->text[n] = '\0';
        out->kind = TOK64_STR;
        return 1;
    }
    l->pos++;
    out->text[0] = c; out->text[1] = '\0';
    switch (c) {
        case '+': out->kind = TOK64_PLUS; break;
        case '-': out->kind = TOK64_MINUS; break;
        case '*': out->kind = TOK64_STAR; break;
        case '/': out->kind = TOK64_SLASH; break;
        case '=': out->kind = TOK64_EQ; break;
        case ';': out->kind = TOK64_SEMI; break;
        case '(': out->kind = TOK64_LPAREN; break;
        case ')': out->kind = TOK64_RPAREN; break;
        case '{': out->kind = TOK64_LBRACE; break;
        case '}': out->kind = TOK64_RBRACE; break;
        case ',': out->kind = TOK64_COMMA; break;
        default:  out->kind = TOK64_OTHER; break;
    }
    return 1;
}
