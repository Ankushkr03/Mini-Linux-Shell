/*
 * parser.c  –  Tokenise user input into commands, handle pipes and '&'.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

/* ------------------------------------------------------------------ */
/*  Strip the trailing newline (if any) from fgets input.             */
/* ------------------------------------------------------------------ */
static void strip_newline(char *str)
{
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

/* ------------------------------------------------------------------ */
/*  parse_input  –  fill a ParsedInput from a raw input string.       */
/*  Returns 0 on success, -1 if the input was empty.                  */
/* ------------------------------------------------------------------ */
int parse_input(char *input, ParsedInput *parsed)
{
    strip_newline(input);

    /* Initialise output struct */
    memset(parsed, 0, sizeof(*parsed));
    parsed->cmd_count     = 0;
    parsed->is_background = 0;

    /* Check for empty string */
    if (strlen(input) == 0)
        return -1;

    /* Detect & remove trailing '&' for background execution */
    {
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '&') {
            parsed->is_background = 1;
            input[len - 1] = '\0';
            /* Trim any trailing space left before '&' */
            len = strlen(input);
            while (len > 0 && input[len - 1] == ' ')
                input[--len] = '\0';
        }
    }

    /* ---- Split on '|' to get separate pipe stages ---- */
    char *pipe_segments[MAX_PIPE_CMDS];
    int   segment_count = 0;

    char *segment = strtok(input, "|");
    while (segment != NULL && segment_count < MAX_PIPE_CMDS) {
        pipe_segments[segment_count++] = segment;
        segment = strtok(NULL, "|");
    }

    /* ---- Tokenise each segment into args ---- */
    for (int i = 0; i < segment_count; i++) {
        SimpleCommand *cmd = &parsed->commands[i];
        cmd->arg_count = 0;

        char *token = strtok(pipe_segments[i], " \t");
        while (token != NULL && cmd->arg_count < MAX_ARGS - 1) {
            cmd->args[cmd->arg_count++] = token;
            token = strtok(NULL, " \t");
        }
        cmd->args[cmd->arg_count] = NULL;   /* execvp needs NULL sentinel */
    }

    parsed->cmd_count = segment_count;

    /* If every segment was empty / whitespace-only, treat as empty */
    if (parsed->cmd_count == 0 ||
        parsed->commands[0].arg_count == 0)
        return -1;

    return 0;
}
