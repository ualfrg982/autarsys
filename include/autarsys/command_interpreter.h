#ifndef AUTARSYS_COMMAND_INTERPRETER_H
#define AUTARSYS_COMMAND_INTERPRETER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <autarsys/command.h>

/* Prepares an empty command registry; no built-in commands are registered. */
bool command_interpreter_init(void);
/* Processes LF-separated confirmed commands sequentially in normal context. */
void command_interpreter_process(const uint32_t *line, size_t line_length,
                                 autarsys_command_cancel_callback_t cancel,
                                 void *cancel_userdata);

#endif
