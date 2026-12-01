#include <autarsys/charset.h>
#include <autarsys/command.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_char(
    const autarsys_command_context_t *context) {
    const autarsys_command_invocation_t *invocation = context->invocation;
    if (invocation->argument_count != 1 || invocation->arguments == 0 ||
        invocation->arguments[0].length != 1 ||
        invocation->arguments[0].data == 0)
        return AUTARSYS_COMMAND_INVALID_PARAMETER;
    if (command_context_should_cancel(context))
        return AUTARSYS_COMMAND_INTERRUPTED;

    uint8_t code;
    if (!autarsys_try_code_from_unicode(invocation->arguments[0].data[0],
                                        &code))
        return AUTARSYS_COMMAND_INVALID_PARAMETER;
    const char *name = autarsys_char_name(code);
    if (name == 0) return AUTARSYS_COMMAND_INVALID_PARAMETER;

    terminal_write_console_line(name);
    return AUTARSYS_COMMAND_OK;
}
