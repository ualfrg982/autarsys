#include <autarsys/command.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_clear(const autarsys_command_invocation_t *invocation) {
    (void)invocation;
    terminal_clear();
    return AUTARSYS_COMMAND_OK;
}
