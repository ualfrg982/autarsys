#ifndef AUTARSYS_COMMAND_INTERPRETER_H
#define AUTARSYS_COMMAND_INTERPRETER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Prepares an empty command registry; no built-in commands are registered. */
bool command_interpreter_init(void);
/* Processes a confirmed Unicode line in normal kernel context. */
void command_interpreter_process(const uint32_t *line, size_t line_length);

#endif
