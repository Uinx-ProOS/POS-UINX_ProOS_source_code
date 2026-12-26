#ifndef PCC_LEXER_H
#define PCC_LEXER_H

typedef enum {
    TOK_EOF = 0,
    TOK_INT_KW,
    TOK_CHAR_KW,
    TOK_SHORT_KW,
    TOK_LONG_KW,
    TOK_VOID_KW,
    TOK_UNSIGNED_KW,
    TOK_SIGNED_KW,
    TOK_CONST_KW,
    TOK_STATIC_KW,
    TOK_EXTERN_KW,
    TOK_TYPEDEF_KW,
    TOK_STRUCT_KW,
    TOK_UNION_KW,
    TOK_ENUM_KW,
    TOK_SIZEOF_KW,
    TOK_RETURN_KW,
    TOK_IF_KW,
    TOK_ELSE_KW,
    TOK_WHILE_KW,
    TOK_DO_KW,
    TOK_FOR_KW,
    TOK_SWITCH_KW,
    TOK_CASE_KW,
    TOK_DEFAULT_KW,
    TOK_ASM_KW,
    TOK_BREAK_KW,
    TOK_CONTINUE_KW,
    TOK_IDENT,
    TOK_NUM,
    TOK_STR,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_SEMI,
    TOK_COMMA,
    TOK_COLON,
    TOK_DOT,
    TOK_ARROW,
    TOK_EQ,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_PERCENT,
    TOK_AMP,
    TOK_PIPE,
    TOK_CARET,
    TOK_TILDE,
    TOK_AMPAMP,
    TOK_PIPEPIPE,
    TOK_SHL,
    TOK_SHR,
    TOK_EQEQ,
    TOK_NEQ,
    TOK_LT,
    TOK_LE,
    TOK_GT,
    TOK_GE,
    TOK_PLUSPLUS,
    TOK_MINUSMINUS,
    TOK_PLUSEQ,
    TOK_MINUSEQ,
    TOK_BANG
} TokenKind;

typedef struct {
    TokenKind kind;
    char text[128];
    long num;
    int line;
} Token;

void lex_init(const char *src);
Token lex_next(void);

#endif
