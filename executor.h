#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

/*
 * execute_command  –  run a parsed input (simple, piped, or background).
 */
void execute_command(ParsedInput *parsed);

/*
 * reap_background  –  non-blocking wait for any finished background children.
 * Call this in the main loop to avoid zombies.
 */
void reap_background(void);

#endif /* EXECUTOR_H */
