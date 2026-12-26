#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ppy3.h"

typedef enum {
    FLOW_NONE = 0,
    FLOW_BREAK,
    FLOW_CONTINUE,
    FLOW_RETURN
} Flow;

typedef struct Env {
    Var vars[MAX_VARS];
    int count;
    struct Env *parent;
} Env;

static Env global_env;
static Program prog;
static Flow cur_flow = FLOW_NONE;
static Val ret_val;
static int has_err = 0;

static void rt_err(int line, const char *msg) {
    fprintf(stderr, "ppy3: line %d: %s\n", line + 1, msg);
    has_err = 1;
}

static char *trim_left(char *s) { while (*s == ' ' || *s == '\t') s++; return s; }
static void trim_right(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) s[--n] = '\0';
}

static int get_indent(const char *s) {
    int n = 0;
    while (*s == ' ' || *s == '\t') { n += (*s == '\t') ? 4 : 1; s++; }
    return n;
}

static void env_set(Env *env, const char *name, Val v) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->vars[i].name, name) == 0) {
            val_free(&env->vars[i].val);
            env->vars[i].val = v;
            return;
        }
    }
    if (env->count >= MAX_VARS) { rt_err(0, "too many variables"); val_free(&v); return; }
    snprintf(env->vars[env->count].name, 64, "%s", name);
    env->vars[env->count].val = v;
    env->count++;
}

static Val *env_get(Env *env, const char *name) {
    for (Env *e = env; e; e = e->parent) {
        for (int i = 0; i < e->count; i++) {
            if (strcmp(e->vars[i].name, name) == 0) return &e->vars[i].val;
        }
    }
    return NULL;
}

static void env_free(Env *env) {
    for (int i = 0; i < env->count; i++) val_free(&env->vars[i].val);
    env->count = 0;
}

static PyFunc *find_func(const char *name) {
    for (int i = 0; i < prog.func_count; i++) {
        if (strcmp(prog.funcs[i].name, name) == 0) return &prog.funcs[i];
    }
    return NULL;
}

static void skip_ws(const char **p) { while (**p == ' ' || **p == '\t') (*p)++; }

static void read_ident(const char **p, char *buf, size_t max) {
    size_t i = 0;
    while ((isalnum((unsigned char)**p) || **p == '_') && i + 1 < max) buf[i++] = *(*p)++;
    buf[i] = '\0';
}

static Val eval_or(const char **p, Env *env, int line);
static void exec_block(int start, int end, int base_indent, Env *env);

static Val eval_call(const char *name, const char **p, Env *env, int line) {
    Val args[MAX_PARAMS];
    int argc = 0;
    skip_ws(p);
    if (**p != ')') {
        for (;;) {
            skip_ws(p);
            if (argc >= MAX_PARAMS) { rt_err(line, "too many arguments"); break; }
            args[argc++] = eval_or(p, env, line);
            skip_ws(p);
            if (**p == ',') { (*p)++; continue; }
            break;
        }
    }
    skip_ws(p);
    if (**p == ')') (*p)++; else rt_err(line, "expected ')'");

    Val res = val_none();
    if (strcmp(name, "print") == 0) {
        for (int i = 0; i < argc; i++) { if (i > 0) printf(" "); val_print(&args[i]); }
        printf("\n");
    } else if (strcmp(name, "len") == 0 && argc == 1) {
        if (args[0].kind == VAL_STR) res = val_int((long)strlen(args[0].sval));
        else if (args[0].kind == VAL_LIST) res = val_int(args[0].len);
        else rt_err(line, "len() requires str or list");
    } else if (strcmp(name, "int") == 0 && argc == 1) {
        if (args[0].kind == VAL_INT || args[0].kind == VAL_BOOL) res = val_int(args[0].ival);
        else if (args[0].kind == VAL_STR) res = val_int(strtol(args[0].sval, NULL, 10));
        else rt_err(line, "cannot convert to int");
    } else if (strcmp(name, "str") == 0 && argc == 1) {
        char buf[64];
        if (args[0].kind == VAL_STR) res = val_str(args[0].sval);
        else if (args[0].kind == VAL_INT) { snprintf(buf, sizeof(buf), "%ld", args[0].ival); res = val_str(buf); }
        else if (args[0].kind == VAL_BOOL) res = val_str(args[0].ival ? "True" : "False");
        else res = val_str("None");
    } else if (strcmp(name, "type") == 0 && argc == 1) {
        res = val_str(val_type_name(&args[0]));
    } else {
        PyFunc *fn = find_func(name);
        if (!fn) {
            rt_err(line, "undefined function");
        } else {
            Env local; memset(&local, 0, sizeof(local));
            local.parent = &global_env;
            for (int i = 0; i < fn->param_count && i < argc; i++) {
                env_set(&local, fn->params[i], val_copy(&args[i]));
            }
            Flow saved = cur_flow;
            cur_flow = FLOW_NONE;
            exec_block(fn->start_line, fn->end_line, fn->indent + 1, &local);
            if (cur_flow == FLOW_RETURN) { res = val_copy(&ret_val); val_free(&ret_val); }
            cur_flow = saved;
            env_free(&local);
        }
    }
    for (int i = 0; i < argc; i++) val_free(&args[i]);
    return res;
}

static Val eval_primary(const char **p, Env *env, int line) {
    skip_ws(p);
    if (**p == '(') {
        (*p)++;
        Val v = eval_or(p, env, line);
        skip_ws(p);
        if (**p == ')') (*p)++; else rt_err(line, "expected ')'");
        return v;
    }
    if (**p == '[') {
        (*p)++;
        Val list = val_list();
        skip_ws(p);
        if (**p != ']') {
            for (;;) {
                val_list_push(&list, eval_or(p, env, line));
                skip_ws(p);
                if (**p == ',') { (*p)++; continue; }
                break;
            }
        }
        skip_ws(p);
        if (**p == ']') (*p)++; else rt_err(line, "expected ']'");
        return list;
    }
    if (**p == '"' || **p == '\'') {
        char q = *(*p)++;
        char buf[512]; size_t i = 0;
        while (**p && **p != q && i + 1 < sizeof(buf)) {
            if (**p == '\\' && (*p)[1]) {
                (*p)++;
                if (**p == 'n') buf[i++] = '\n';
                else if (**p == 't') buf[i++] = '\t';
                else buf[i++] = **p;
                (*p)++;
            } else buf[i++] = *(*p)++;
        }
        buf[i] = '\0';
        if (**p == q) (*p)++;
        return val_str(buf);
    }
    if (**p == '-' && isdigit((unsigned char)(*p)[1])) {
        char *end = NULL;
        long v = strtol(*p, &end, 10);
        *p = end;
        return val_int(v);
    }
    if (isdigit((unsigned char)**p)) {
        char *end = NULL;
        long v = strtol(*p, &end, 10);
        *p = end;
        return val_int(v);
    }
    if (isalpha((unsigned char)**p) || **p == '_') {
        char name[64];
        read_ident(p, name, sizeof(name));
        if (strcmp(name, "True") == 0) return val_bool(1);
        if (strcmp(name, "False") == 0) return val_bool(0);
        if (strcmp(name, "None") == 0) return val_none();
        skip_ws(p);
        if (**p == '(') { (*p)++; return eval_call(name, p, env, line); }
        Val *v = env_get(env, name);
        if (!v) { rt_err(line, "undefined variable"); return val_none(); }
        Val cur = val_copy(v);
        while (**p == '[') {
            (*p)++;
            Val idx = eval_or(p, env, line);
            skip_ws(p);
            if (**p == ']') (*p)++; else rt_err(line, "expected ']'");
            if (cur.kind == VAL_LIST && idx.kind == VAL_INT && idx.ival >= 0 && idx.ival < cur.len) {
                Val next = val_copy(&cur.items[idx.ival]);
                val_free(&cur); cur = next;
            } else if (cur.kind == VAL_STR && idx.kind == VAL_INT && idx.ival >= 0 && idx.ival < (long)strlen(cur.sval)) {
                char c[2] = { cur.sval[idx.ival], '\0' };
                val_free(&cur); cur = val_str(c);
            } else {
                rt_err(line, "index out of range");
                val_free(&cur); cur = val_none();
            }
            val_free(&idx);
            skip_ws(p);
        }
        return cur;
    }
    rt_err(line, "unexpected token in expression");
    return val_none();
}

static Val eval_unary(const char **p, Env *env, int line) {
    skip_ws(p);
    if (**p == '-') { (*p)++; Val v = eval_unary(p, env, line); if (v.kind == VAL_INT) v.ival = -v.ival; return v; }
    if (strncmp(*p, "not", 3) == 0 && isspace((unsigned char)(*p)[3])) {
        *p += 3;
        Val v = eval_unary(p, env, line);
        int b = !val_truthy(&v); val_free(&v);
        return val_bool(b);
    }
    return eval_primary(p, env, line);
}

static Val eval_mul(const char **p, Env *env, int line) {
    Val l = eval_unary(p, env, line);
    for (;;) {
        skip_ws(p);
        if ((*p)[0] == '/' && (*p)[1] == '/') {
            *p += 2; Val r = eval_unary(p, env, line);
            if (l.kind == VAL_INT && r.kind == VAL_INT && r.ival != 0) l.ival /= r.ival;
            val_free(&r);
        } else if (**p == '*') {
            (*p)++; Val r = eval_unary(p, env, line);
            if (l.kind == VAL_INT && r.kind == VAL_INT) l.ival *= r.ival;
            else if (l.kind == VAL_STR && r.kind == VAL_INT) {
                long n = r.ival > 0 ? r.ival : 0;
                size_t sl = strlen(l.sval);
                char *buf = (char *)malloc(sl * (size_t)n + 1);
                for (long i = 0; i < n; i++) memcpy(buf + (size_t)i * sl, l.sval, sl);
                buf[sl * (size_t)n] = '\0';
                val_free(&l); l = val_str(buf); free(buf);
            }
            val_free(&r);
        } else if (**p == '%') {
            (*p)++; Val r = eval_unary(p, env, line);
            if (l.kind == VAL_INT && r.kind == VAL_INT && r.ival != 0) l.ival %= r.ival;
            val_free(&r);
        } else break;
    }
    return l;
}

static Val eval_add(const char **p, Env *env, int line) {
    Val l = eval_mul(p, env, line);
    for (;;) {
        skip_ws(p);
        if (**p == '+') {
            (*p)++; Val r = eval_mul(p, env, line);
            if (l.kind == VAL_INT && r.kind == VAL_INT) l.ival += r.ival;
            else if (l.kind == VAL_STR && r.kind == VAL_STR) {
                size_t nl = strlen(l.sval), nr = strlen(r.sval);
                char *buf = (char *)malloc(nl + nr + 1);
                memcpy(buf, l.sval, nl); memcpy(buf + nl, r.sval, nr + 1);
                val_free(&l); l = val_str(buf); free(buf);
            }
            val_free(&r);
        } else if (**p == '-') {
            (*p)++; Val r = eval_mul(p, env, line);
            if (l.kind == VAL_INT && r.kind == VAL_INT) l.ival -= r.ival;
            val_free(&r);
        } else break;
    }
    return l;
}

static Val eval_cmp(const char **p, Env *env, int line) {
    Val l = eval_add(p, env, line);
    skip_ws(p);
    int op = 0;
    if ((*p)[0] == '=' && (*p)[1] == '=') { op = 1; *p += 2; }
    else if ((*p)[0] == '!' && (*p)[1] == '=') { op = 2; *p += 2; }
    else if ((*p)[0] == '<' && (*p)[1] == '=') { op = 3; *p += 2; }
    else if ((*p)[0] == '>' && (*p)[1] == '=') { op = 4; *p += 2; }
    else if (**p == '<') { op = 5; (*p)++; }
    else if (**p == '>') { op = 6; (*p)++; }
    if (!op) return l;
    Val r = eval_add(p, env, line);
    int res = 0;
    if (l.kind == VAL_STR && r.kind == VAL_STR) {
        int c = strcmp(l.sval, r.sval);
        if (op == 1) res = (c == 0); else if (op == 2) res = (c != 0);
        else if (op == 3) res = (c <= 0); else if (op == 4) res = (c >= 0);
        else if (op == 5) res = (c < 0);  else if (op == 6) res = (c > 0);
    } else {
        long a = l.ival, b = r.ival;
        if (op == 1) res = (a == b); else if (op == 2) res = (a != b);
        else if (op == 3) res = (a <= b); else if (op == 4) res = (a >= b);
        else if (op == 5) res = (a < b);  else if (op == 6) res = (a > b);
    }
    val_free(&l); val_free(&r);
    return val_bool(res);
}

static Val eval_and(const char **p, Env *env, int line) {
    Val l = eval_cmp(p, env, line);
    for (;;) {
        skip_ws(p);
        if (strncmp(*p, "and", 3) == 0 && !isalnum((unsigned char)(*p)[3])) {
            *p += 3;
            Val r = eval_cmp(p, env, line);
            int b = val_truthy(&l) && val_truthy(&r);
            val_free(&l); val_free(&r); l = val_bool(b);
        } else break;
    }
    return l;
}

static Val eval_or(const char **p, Env *env, int line) {
    Val l = eval_and(p, env, line);
    for (;;) {
        skip_ws(p);
        if (strncmp(*p, "or", 2) == 0 && !isalnum((unsigned char)(*p)[2])) {
            *p += 2;
            Val r = eval_and(p, env, line);
            int b = val_truthy(&l) || val_truthy(&r);
            val_free(&l); val_free(&r); l = val_bool(b);
        } else break;
    }
    return l;
}

static int find_block_end(int start, int end, int body_indent) {
    int i = start;
    while (i < end) {
        char *t = trim_left(prog.lines[i]);
        if (*t == '\0' || *t == '#') { i++; continue; }
        if (get_indent(prog.lines[i]) < body_indent) break;
        i++;
    }
    return i;
}

static void exec_block(int start, int end, int base_indent, Env *env) {
    int i = start;
    while (i < end && !has_err && cur_flow == FLOW_NONE) {
        char *raw = prog.lines[i];
        char *s = trim_left(raw);
        if (*s == '\0' || *s == '#') { i++; continue; }
        int ind = get_indent(raw);
        if (ind < base_indent) break;

        if (strcmp(s, "pass") == 0) { i++; continue; }
        if (strcmp(s, "break") == 0) { cur_flow = FLOW_BREAK; return; }
        if (strcmp(s, "continue") == 0) { cur_flow = FLOW_CONTINUE; return; }
        if (strncmp(s, "return", 6) == 0 && (s[6] == '\0' || isspace((unsigned char)s[6]))) {
            const char *p = s + 6; skip_ws(&p);
            val_free(&ret_val);
            ret_val = (*p && *p != '#') ? eval_or(&p, env, i) : val_none();
            cur_flow = FLOW_RETURN;
            return;
        }
        if (strncmp(s, "def ", 4) == 0) {
            PyFunc *fn = &prog.funcs[prog.func_count++];
            memset(fn, 0, sizeof(*fn));
            fn->indent = ind;
            const char *p = s + 4; skip_ws(&p);
            read_ident(&p, fn->name, sizeof(fn->name));
            skip_ws(&p); if (*p == '(') p++;
            for (;;) {
                skip_ws(&p); if (*p == ')' || !*p) break;
                read_ident(&p, fn->params[fn->param_count++], 64);
                skip_ws(&p); if (*p == ',') p++;
            }
            fn->start_line = i + 1;
            fn->end_line = find_block_end(i + 1, end, ind + 1);
            i = fn->end_line;
            continue;
        }
        if (strncmp(s, "if ", 3) == 0) {
            int taken = 0;
            const char *p = s + 3;
            Val c = eval_or(&p, env, i);
            int bend = find_block_end(i + 1, end, ind + 1);
            if (val_truthy(&c)) { taken = 1; exec_block(i + 1, bend, ind + 1, env); }
            val_free(&c);
            i = bend;
            while (i < end && !has_err && cur_flow == FLOW_NONE) {
                char *ns = trim_left(prog.lines[i]);
                int nind = get_indent(prog.lines[i]);
                if (*ns == '\0' || *ns == '#') { i++; continue; }
                if (nind != ind) break;
                if (strncmp(ns, "elif ", 5) == 0) {
                    int nbend = find_block_end(i + 1, end, ind + 1);
                    if (!taken) {
                        const char *ep = ns + 5;
                        Val ec = eval_or(&ep, env, i);
                        if (val_truthy(&ec)) { taken = 1; exec_block(i + 1, nbend, ind + 1, env); }
                        val_free(&ec);
                    }
                    i = nbend;
                } else if (strncmp(ns, "else:", 5) == 0) {
                    int nbend = find_block_end(i + 1, end, ind + 1);
                    if (!taken) exec_block(i + 1, nbend, ind + 1, env);
                    i = nbend;
                    break;
                } else break;
            }
            continue;
        }
        if (strncmp(s, "while ", 6) == 0) {
            int bend = find_block_end(i + 1, end, ind + 1);
            while (!has_err) {
                const char *p = s + 6;
                Val c = eval_or(&p, env, i);
                int ok = val_truthy(&c); val_free(&c);
                if (!ok) break;
                exec_block(i + 1, bend, ind + 1, env);
                if (cur_flow == FLOW_BREAK) { cur_flow = FLOW_NONE; break; }
                if (cur_flow == FLOW_CONTINUE) { cur_flow = FLOW_NONE; continue; }
                if (cur_flow == FLOW_RETURN) break;
            }
            i = bend;
            continue;
        }
        if (strncmp(s, "for ", 4) == 0) {
            const char *p = s + 4; skip_ws(&p);
            char var[64]; read_ident(&p, var, sizeof(var));
            skip_ws(&p);
            if (strncmp(p, "in ", 3) != 0) { rt_err(i, "expected 'in'"); return; }
            p += 3; skip_ws(&p);
            int bend = find_block_end(i + 1, end, ind + 1);
            if (strncmp(p, "range(", 6) == 0) {
                p += 6;
                Val a = eval_or(&p, env, i);
                long start_v = 0, stop_v = a.ival;
                skip_ws(&p);
                if (*p == ',') {
                    p++;
                    Val b = eval_or(&p, env, i);
                    start_v = a.ival; stop_v = b.ival;
                    val_free(&b);
                }
                val_free(&a);
                for (long k = start_v; k < stop_v && !has_err; k++) {
                    env_set(env, var, val_int(k));
                    exec_block(i + 1, bend, ind + 1, env);
                    if (cur_flow == FLOW_BREAK) { cur_flow = FLOW_NONE; break; }
                    if (cur_flow == FLOW_CONTINUE) { cur_flow = FLOW_NONE; continue; }
                    if (cur_flow == FLOW_RETURN) break;
                }
            } else {
                Val seq = eval_or(&p, env, i);
                if (seq.kind == VAL_LIST) {
                    for (int k = 0; k < seq.len && !has_err; k++) {
                        env_set(env, var, val_copy(&seq.items[k]));
                        exec_block(i + 1, bend, ind + 1, env);
                        if (cur_flow == FLOW_BREAK) { cur_flow = FLOW_NONE; break; }
                        if (cur_flow == FLOW_CONTINUE) { cur_flow = FLOW_NONE; continue; }
                        if (cur_flow == FLOW_RETURN) break;
                    }
                } else rt_err(i, "for loop expects range() or list");
                val_free(&seq);
            }
            i = bend;
            continue;
        }
        /* Check list.append(x) */
        const char *dot = strstr(s, ".append(");
        if (dot) {
            char vname[64];
            size_t len = (size_t)(dot - s);
            if (len >= sizeof(vname)) len = sizeof(vname) - 1;
            memcpy(vname, s, len); vname[len] = '\0';
            Val *lv = env_get(env, vname);
            const char *p = dot + 8;
            Val item = eval_or(&p, env, i);
            if (lv && lv->kind == VAL_LIST) val_list_push(lv, item);
            else { rt_err(i, "append() requires a list"); val_free(&item); }
            i++; continue;
        }
        /* Assignment (=, +=, -=) */
        const char *p = s;
        if (isalpha((unsigned char)*p) || *p == '_') {
            char name[64]; read_ident(&p, name, sizeof(name));
            skip_ws(&p);
            if (p[0] == '=' && p[1] != '=') {
                p++; Val v = eval_or(&p, env, i);
                env_set(env, name, v);
                i++; continue;
            }
            if (p[0] == '+' && p[1] == '=') {
                p += 2; Val r = eval_or(&p, env, i);
                Val *cur = env_get(env, name);
                if (cur && cur->kind == VAL_INT && r.kind == VAL_INT) cur->ival += r.ival;
                else rt_err(i, "invalid '+=' operands");
                val_free(&r); i++; continue;
            }
            if (p[0] == '-' && p[1] == '=') {
                p += 2; Val r = eval_or(&p, env, i);
                Val *cur = env_get(env, name);
                if (cur && cur->kind == VAL_INT && r.kind == VAL_INT) cur->ival -= r.ival;
                else rt_err(i, "invalid '-=' operands");
                val_free(&r); i++; continue;
            }
        }
        /* Expression statement */
        p = s;
        Val v = eval_or(&p, env, i);
        val_free(&v);
        i++;
    }
}

int ppy3_run_source(const char *src, const char *filename) {
    (void)filename;
    memset(&prog, 0, sizeof(prog));
    has_err = 0; cur_flow = FLOW_NONE;
    const char *p = src;
    while (*p && prog.line_count < MAX_LINES) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        char *ln = (char *)malloc(len + 1);
        memcpy(ln, p, len); ln[len] = '\0';
        trim_right(ln);
        prog.lines[prog.line_count++] = ln;
        if (!nl) break;
        p = nl + 1;
    }
    exec_block(0, prog.line_count, 0, &global_env);
    for (int i = 0; i < prog.line_count; i++) free(prog.lines[i]);
    return has_err ? 1 : 0;
}

void ppy3_repl(void) {
    char line[512];
    printf("ProOS Python Runner (ppy3 %s)\n", PPY3_VERSION);
    for (;;) {
        printf(">>> ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) { printf("\n"); break; }
        trim_right(line);
        if (strcmp(line, "exit()") == 0 || strcmp(line, "quit()") == 0) break;
        if (line[0] == '\0') continue;
        ppy3_run_source(line, "<stdin>");
    }
}
