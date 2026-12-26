#include "psh_ast.h"
#include <string.h>

void psh_arena_init(psh_arena_t *a) {
    memset(a, 0, sizeof(*a));
}

static psh_cmd_t *alloc_node(psh_arena_t *a, psh_node_type_t type) {
    if (!a || a->used >= PSH_MAX_NODES) return 0;
    psh_cmd_t *c = &a->pool[a->used++];
    memset(c, 0, sizeof(*c));
    c->type = type;
    return c;
}

static void skip_ws(const char **ps) {
    while (**ps == ' ' || **ps == '\t' || **ps == '\r' || **ps == '\n') (*ps)++;
}

static int get_tok(const char **ps, char *out, int out_sz) {
    skip_ws(ps);
    const char *s = *ps;
    if (!*s) return 0;
    if (*s == '|' || *s == ';' || *s == '&' || *s == '(' || *s == ')' || *s == '<') {
        int tok = (unsigned char)*s;
        (*ps)++;
        if (out && out_sz > 1) { out[0] = (char)tok; out[1] = '\0'; }
        return tok;
    }
    if (*s == '>') {
        (*ps)++;
        if (**ps == '>') {
            (*ps)++;
            if (out && out_sz > 2) { out[0] = '>'; out[1] = '>'; out[2] = '\0'; }
            return '+'; /* append >> */
        }
        if (out && out_sz > 1) { out[0] = '>'; out[1] = '\0'; }
        return '>';
    }
    int n = 0;
    while (**ps && **ps != ' ' && **ps != '\t' && **ps != '\r' && **ps != '\n'
           && **ps != '|' && **ps != ';' && **ps != '&' && **ps != '(' && **ps != ')'
           && **ps != '<' && **ps != '>') {
        if (out && n + 1 < out_sz) out[n++] = **ps;
        (*ps)++;
    }
    if (out) out[n] = '\0';
    return 'a';
}

static int peek_tok(const char *s) {
    return get_tok(&s, 0, 0);
}

static psh_cmd_t *parse_line(psh_arena_t *a, const char **ps);

static psh_cmd_t *parse_redirs(psh_arena_t *a, psh_cmd_t *cmd, const char **ps) {
    for (;;) {
        int t = peek_tok(*ps);
        if (t != '<' && t != '>' && t != '+') break;
        char dummy[8];
        get_tok(ps, dummy, (int)sizeof(dummy));
        char fname[64];
        if (get_tok(ps, fname, (int)sizeof(fname)) != 'a') break;
        psh_cmd_t *r = alloc_node(a, PSH_REDIR);
        if (!r) break;
        r->left = cmd;
        size_t flen = strlen(fname);
        if (flen >= sizeof(r->redir_file)) flen = sizeof(r->redir_file) - 1;
        memcpy(r->redir_file, fname, flen);
        r->redir_file[flen] = '\0';
        r->redir_mode = (t == '<') ? 0 : (t == '>') ? 1 : 2;
        cmd = r;
    }
    return cmd;
}

static psh_cmd_t *parse_exec(psh_arena_t *a, const char **ps) {
    if (peek_tok(*ps) == '(') {
        get_tok(ps, 0, 0);
        psh_cmd_t *sub = parse_line(a, ps);
        if (peek_tok(*ps) == ')') get_tok(ps, 0, 0);
        return parse_redirs(a, sub, ps);
    }
    psh_cmd_t *cmd = alloc_node(a, PSH_EXEC);
    if (!cmd) return 0;
    while (**ps) {
        int t = peek_tok(*ps);
        if (t == 0 || t == '|' || t == ';' || t == '&' || t == ')') break;
        if (t == '<' || t == '>' || t == '+') {
            cmd = parse_redirs(a, cmd, ps);
            continue;
        }
        char tok[32];
        if (get_tok(ps, tok, (int)sizeof(tok)) == 'a' && cmd->argc < PSH_MAX_ARGS) {
            size_t tlen = strlen(tok);
            if (tlen >= sizeof(cmd->argv[0])) tlen = sizeof(cmd->argv[0]) - 1;
            memcpy(cmd->argv[cmd->argc], tok, tlen);
            cmd->argv[cmd->argc][tlen] = '\0';
            cmd->argc++;
        }
    }
    return cmd;
}

static psh_cmd_t *parse_pipe(psh_arena_t *a, const char **ps) {
    psh_cmd_t *cmd = parse_exec(a, ps);
    if (peek_tok(*ps) == '|') {
        get_tok(ps, 0, 0);
        psh_cmd_t *p = alloc_node(a, PSH_PIPE);
        if (!p) return cmd;
        p->left = cmd;
        p->right = parse_pipe(a, ps);
        return p;
    }
    return cmd;
}

static psh_cmd_t *parse_line(psh_arena_t *a, const char **ps) {
    psh_cmd_t *cmd = parse_pipe(a, ps);
    if (peek_tok(*ps) == '&') {
        get_tok(ps, 0, 0);
        psh_cmd_t *b = alloc_node(a, PSH_BACK);
        if (b) { b->left = cmd; cmd = b; }
    }
    if (peek_tok(*ps) == ';') {
        get_tok(ps, 0, 0);
        psh_cmd_t *l = alloc_node(a, PSH_LIST);
        if (l) {
            l->left = cmd;
            l->right = parse_line(a, ps);
            cmd = l;
        }
    }
    return cmd;
}

psh_cmd_t *psh_parse_line(psh_arena_t *a, const char *line) {
    if (!a || !line) return 0;
    const char *p = line;
    return parse_line(a, &p);
}

int psh_count_nodes(const psh_cmd_t *cmd) {
    if (!cmd) return 0;
    return 1 + psh_count_nodes(cmd->left) + psh_count_nodes(cmd->right);
}
