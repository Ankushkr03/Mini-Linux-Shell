/*
 * shell.c  –  Mini Linux Shell
 *
 * Main entry point: shell loop, prompt display, signal handling.
 *
 * Demonstrates:
 *   • fork() / exec() / wait()  –  process management
 *   • pipe() / dup2()           –  inter-process communication
 *   • signal()                  –  signal handling
 *   • chdir()                   –  built-in cd
 *   • Background processes      –  '&' operator
 *   • Command history           –  ring buffer
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "parser.h"
#include "builtins.h"
#include "executor.h"

/* ------------------------------------------------------------------ */
/*  Colour codes for a pretty prompt                                  */
/* ------------------------------------------------------------------ */
#define COLOR_BOLD_CYAN   "\033[1;36m"
#define COLOR_BOLD_GREEN  "\033[1;32m"
#define COLOR_RESET       "\033[0m"

/* ------------------------------------------------------------------ */
/*  Signal handler  –  catch SIGINT (Ctrl+C) so it doesn't kill the   */
/*  shell itself; just print a fresh prompt.                          */
/* ------------------------------------------------------------------ */
static void sigint_handler(int sig)
{
    (void)sig;
    printf("\n");
    /* Re-display prompt after ^C */
    printf(COLOR_BOLD_CYAN "mini-shell" COLOR_RESET
           COLOR_BOLD_GREEN "> " COLOR_RESET);
    fflush(stdout);
}

/* ------------------------------------------------------------------ */
/*  Display the shell prompt                                          */
/* ------------------------------------------------------------------ */
static void print_prompt(void)
{
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf(COLOR_BOLD_CYAN "mini-shell" COLOR_RESET
               ":" COLOR_BOLD_GREEN "%s" COLOR_RESET "> ", cwd);
    } else {
        printf(COLOR_BOLD_CYAN "mini-shell" COLOR_RESET
               COLOR_BOLD_GREEN "> " COLOR_RESET);
    }
    fflush(stdout);
}

/* ------------------------------------------------------------------ */
/*  Print a startup banner                                            */
/* ------------------------------------------------------------------ */
static void print_banner(void)
{
    printf("\n");
    printf(COLOR_BOLD_CYAN
           "  ╔══════════════════════════════════════════╗\n"
           "  ║         🐧 Mini Linux Shell 🐧          ║\n"
           "  ║    Type 'help' for available commands    ║\n"
           "  ║    Type 'exit' to quit                   ║\n"
           "  ╚══════════════════════════════════════════╝\n"
           COLOR_RESET);
    printf("\n");
}

/* ------------------------------------------------------------------ */
/*  main  –  the shell loop                                           */
/* ------------------------------------------------------------------ */
int main(void)
{
    char input[MAX_INPUT];
    ParsedInput parsed;

    /* Register signal handlers */
    signal(SIGINT,  sigint_handler);  /* Ctrl+C  */
    signal(SIGTSTP, SIG_IGN);        /* Ctrl+Z  – ignore */

    init_history();
    print_banner();

    while (1) {
        /* Reap any finished background processes */
        reap_background();

        print_prompt();

        /* Read a line of input */
        if (fgets(input, sizeof(input), stdin) == NULL) {
            /* EOF (Ctrl+D) → exit gracefully */
            printf("\n");
            break;
        }

        /* Skip empty lines */
        if (input[0] == '\n')
            continue;

        /* Save raw input to history (before parsing mutates it) */
        {
            char history_copy[MAX_INPUT];
            strncpy(history_copy, input, MAX_INPUT - 1);
            history_copy[MAX_INPUT - 1] = '\0';
            /* Strip trailing newline for clean history */
            size_t len = strlen(history_copy);
            if (len > 0 && history_copy[len - 1] == '\n')
                history_copy[len - 1] = '\0';
            add_to_history(history_copy);
        }

        /* Parse the input */
        if (parse_input(input, &parsed) != 0)
            continue;

        /* Check for built-in commands (only when not piped) */
        if (parsed.cmd_count == 1 &&
            is_builtin(parsed.commands[0].args[0])) {
            int ret = execute_builtin(parsed.commands[0].args);
            if (ret == 1)
                break;  /* exit command */
            continue;
        }

        /* Execute external command(s) */
        execute_command(&parsed);
    }

    printf("Goodbye! 👋\n");
    return 0;
}
