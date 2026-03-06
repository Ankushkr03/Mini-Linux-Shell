#ifndef BUILTINS_H
#define BUILTINS_H

#define HISTORY_SIZE 100

/*
 * is_builtin  –  return 1 if the command name is a built-in, 0 otherwise.
 */
int is_builtin(const char *cmd);

/*
 * execute_builtin  –  run a built-in command.
 * Returns  0  on success,
 *          1  to signal the shell to exit,
 *         -1  on error.
 */
int execute_builtin(char **args);

/*
 * add_to_history  –  store a command string in the history ring buffer.
 */
void add_to_history(const char *cmd);

/*
 * init_history  –  initialise the history subsystem.
 */
void init_history(void);

#endif /* BUILTINS_H */
