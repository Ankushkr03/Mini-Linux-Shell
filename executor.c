/*
 * executor.c  –  Process management: fork/exec, pipes, background jobs.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "executor.h"
#include "builtins.h"

/* ------------------------------------------------------------------ */
/*  reap_background  –  collect any finished background children      */
/*  (called from the main loop to prevent zombie processes).          */
/* ------------------------------------------------------------------ */
void reap_background(void)
{
    int   status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("[Done]  PID %d finished\n", pid);
    }
}

/* ------------------------------------------------------------------ */
/*  execute_simple  –  run a single (non-piped) command.              */
/* ------------------------------------------------------------------ */
static void execute_simple(SimpleCommand *cmd, int background)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("mini-shell: fork");
        return;
    }

    if (pid == 0) {
        /* ---------- Child process ---------- */
        execvp(cmd->args[0], cmd->args);
        /* If execvp returns, the command was not found */
        fprintf(stderr, "mini-shell: %s: command not found\n", cmd->args[0]);
        exit(EXIT_FAILURE);
    }

    /* ---------- Parent process ---------- */
    if (background) {
        printf("[BG]  PID %d\n", pid);
        /* Don't wait — the main loop's reap_background() handles it */
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

/* ------------------------------------------------------------------ */
/*  execute_piped  –  run a pipeline of N commands.                   */
/*                                                                    */
/*    cmd0 | cmd1 | … | cmdN-1                                        */
/*                                                                    */
/*  We create (N-1) pipes and fork N children, wiring stdout→stdin    */
/*  between successive stages.                                        */
/* ------------------------------------------------------------------ */
static void execute_piped(ParsedInput *parsed)
{
    int n = parsed->cmd_count;
    int pipefds[2 * (n - 1)];   /* pairs of (read, write) */

    /* Create all pipes */
    for (int i = 0; i < n - 1; i++) {
        if (pipe(pipefds + i * 2) < 0) {
            perror("mini-shell: pipe");
            return;
        }
    }

    pid_t pids[n];

    for (int i = 0; i < n; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("mini-shell: fork");
            return;
        }

        if (pids[i] == 0) {
            /* ---- Child i ---- */

            /* If not the first command, get stdin from previous pipe */
            if (i > 0) {
                dup2(pipefds[(i - 1) * 2], STDIN_FILENO);
            }

            /* If not the last command, send stdout to next pipe */
            if (i < n - 1) {
                dup2(pipefds[i * 2 + 1], STDOUT_FILENO);
            }

            /* Close all pipe fds in the child */
            for (int j = 0; j < 2 * (n - 1); j++)
                close(pipefds[j]);

            execvp(parsed->commands[i].args[0],
                   parsed->commands[i].args);

            fprintf(stderr, "mini-shell: %s: command not found\n",
                    parsed->commands[i].args[0]);
            exit(EXIT_FAILURE);
        }
    }

    /* ---- Parent: close all pipe fds ---- */
    for (int j = 0; j < 2 * (n - 1); j++)
        close(pipefds[j]);

    /* Wait for every child in the pipeline */
    if (!parsed->is_background) {
        for (int i = 0; i < n; i++)
            waitpid(pids[i], NULL, 0);
    } else {
        printf("[BG]  Pipeline launched\n");
    }
}

/* ------------------------------------------------------------------ */
/*  execute_command  –  public entry point                            */
/* ------------------------------------------------------------------ */
void execute_command(ParsedInput *parsed)
{
    if (parsed->cmd_count == 0)
        return;

    if (parsed->cmd_count == 1) {
        execute_simple(&parsed->commands[0], parsed->is_background);
    } else {
        execute_piped(parsed);
    }
}
