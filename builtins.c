/*
 * builtins.c  –  Built-in shell commands: cd, exit, history, help.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "builtins.h"

/* ------------------------------------------------------------------ */
/*  Command history ring-buffer                                       */
/* ------------------------------------------------------------------ */
static char *history[HISTORY_SIZE];
static int   history_count = 0;

void init_history(void)
{
    memset(history, 0, sizeof(history));
    history_count = 0;
}

void add_to_history(const char *cmd)
{
    if (cmd == NULL || strlen(cmd) == 0)
        return;

    int idx = history_count % HISTORY_SIZE;

    /* Free old entry if the ring buffer has wrapped */
    if (history[idx] != NULL)
        free(history[idx]);

    history[idx] = strdup(cmd);
    history_count++;
}

static void print_history(void)
{
    int start = 0;
    if (history_count > HISTORY_SIZE)
        start = history_count - HISTORY_SIZE;

    for (int i = start; i < history_count; i++) {
        int idx = i % HISTORY_SIZE;
        printf("  %4d  %s\n", i + 1, history[idx]);
    }
}

/* ------------------------------------------------------------------ */
/*  Built-in command table                                            */
/* ------------------------------------------------------------------ */
static const char *builtin_names[] = {
    "cd",
    "exit",
    "history",
    "help",
    NULL
};

int is_builtin(const char *cmd)
{
    if (cmd == NULL) return 0;
    for (int i = 0; builtin_names[i] != NULL; i++) {
        if (strcmp(cmd, builtin_names[i]) == 0)
            return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/*  execute_builtin                                                   */
/*  Returns:  0  – success                                            */
/*            1  – shell should exit                                  */
/*           -1  – error                                              */
/* ------------------------------------------------------------------ */
int execute_builtin(char **args)
{
    if (args[0] == NULL) return -1;

    /* ---- cd ---- */
    if (strcmp(args[0], "cd") == 0) {
        const char *dir = args[1];
        if (dir == NULL)
            dir = getenv("HOME");
        if (dir == NULL) {
            fprintf(stderr, "mini-shell: cd: HOME not set\n");
            return -1;
        }
        if (chdir(dir) != 0) {
            perror("mini-shell: cd");
            return -1;
        }
        return 0;
    }

    /* ---- exit ---- */
    if (strcmp(args[0], "exit") == 0) {
        return 1;   /* signal main loop to quit */
    }

    /* ---- history ---- */
    if (strcmp(args[0], "history") == 0) {
        print_history();
        return 0;
    }

    /* ---- help ---- */
    if (strcmp(args[0], "help") == 0) {
        printf("\n");
        printf("  ╔══════════════════════════════════════╗\n");
        printf("  ║       Mini Linux Shell — Help        ║\n");
        printf("  ╠══════════════════════════════════════╣\n");
        printf("  ║  Built-in commands:                  ║\n");
        printf("  ║    cd [dir]   Change directory       ║\n");
        printf("  ║    exit       Exit the shell         ║\n");
        printf("  ║    history    Show command history   ║\n");
        printf("  ║    help       Show this message      ║\n");
        printf("  ╠══════════════════════════════════════╣\n");
        printf("  ║  Features:                           ║\n");
        printf("  ║    cmd1 | cmd2   Pipe commands       ║\n");
        printf("  ║    command &     Run in background   ║\n");
        printf("  ╚══════════════════════════════════════╝\n");
        printf("\n");
        return 0;
    }

    return -1;
}
