#ifndef PROOS_PSH_AST_H
#define PROOS_PSH_AST_H

#include <stdint.h>

#define PSH_MAX_ARGS  16
#define PSH_MAX_NODES 64

typedef enum {
    PSH_EXEC = 1,
    PSH_REDIR,
    PSH_PIPE,
    PSH_LIST,
    PSH_BACK
} psh_node_type_t;

typedef struct psh_cmd {
    psh_node_type_t type;
    int             argc;
    char            argv[PSH_MAX_ARGS][32];
    char            redir_file[64];
    int             redir_mode; /* 0=in, 1=out, 2=append */
    struct psh_cmd *left;
    struct psh_cmd *right;
} psh_cmd_t;

typedef struct {
    psh_cmd_t pool[PSH_MAX_NODES];
    int       used;
} psh_arena_t;

void       psh_arena_init(psh_arena_t *a);
psh_cmd_t *psh_parse_line(psh_arena_t *a, const char *line);
int        psh_count_nodes(const psh_cmd_t *cmd);

#endif
