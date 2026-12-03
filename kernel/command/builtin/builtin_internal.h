#ifndef AUTARSYS_BUILTIN_INTERNAL_H
#define AUTARSYS_BUILTIN_INTERNAL_H

#include <autarsys/command.h>

autarsys_command_result_t builtin_test(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_say(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_clear(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_color(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_info(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_help(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_command(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_char(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_reboot(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_record(const autarsys_command_context_t *context);
autarsys_command_result_t builtin_play(const autarsys_command_context_t *context);

#endif
