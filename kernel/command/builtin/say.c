#include <autarsys/command.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_say(const autarsys_command_context_t *context) {
    const autarsys_command_invocation_t *invocation = context->invocation;
    if (invocation->argument_text.length == 0 || invocation->argument_text.data == 0)
        return AUTARSYS_COMMAND_INVALID_PARAMETER;
    if (command_context_should_cancel(context)) return AUTARSYS_COMMAND_INTERRUPTED;
    terminal_write_console_codepoints_line(invocation->argument_text.data,
                                           invocation->argument_text.length);
    return AUTARSYS_COMMAND_OK;
}
