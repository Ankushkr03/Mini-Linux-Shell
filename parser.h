#ifndef PARSER_H
#define PARSER_H

#define MAX_ARGS      64
#define MAX_INPUT     1024
#define MAX_PIPE_CMDS 16

/* Represents a single command (one stage in a pipeline) */
typedef struct {
    char *args[MAX_ARGS];   /* NULL-terminated argument list for execvp */
    int   arg_count;
} SimpleCommand;

/* Represents the full parsed input line */
typedef struct {
    SimpleCommand commands[MAX_PIPE_CMDS];
    int  cmd_count;         /* number of pipe stages (1 = no pipe) */
    int  is_background;     /* 1 if '&' was at the end */
} ParsedInput;

/*
 * parse_input  –  tokenise raw input into a ParsedInput struct.
 * Returns 0 on success, -1 on empty / error.
 */
int parse_input(char *input, ParsedInput *parsed);

#endif /* PARSER_H */
