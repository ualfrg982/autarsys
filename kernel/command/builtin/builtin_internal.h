#ifndef AUTARSYS_BUILTIN_INTERNAL_H
#define AUTARSYS_BUILTIN_INTERNAL_H

#include <autarsys/command.h>

autarsys_command_result_t builtin_test(const autarsys_command_invocation_t *invocation);
autarsys_command_result_t builtin_say(const autarsys_command_invocation_t *invocation);
autarsys_command_result_t builtin_clear(const autarsys_command_invocation_t *invocation);
autarsys_command_result_t builtin_color(const autarsys_command_invocation_t *invocation);
autarsys_command_result_t builtin_info(const autarsys_command_invocation_t *invocation);
autarsys_command_result_t builtin_help(const autarsys_command_invocation_t *invocation);

#endif
