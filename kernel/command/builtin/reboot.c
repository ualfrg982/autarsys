#include <autarsys/command.h>
#include <autarsys/reboot.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_reboot(
    const autarsys_command_context_t *context) {
    if (command_context_should_cancel(context))
        return AUTARSYS_COMMAND_INTERRUPTED;

    terminal_write_console_line("Restarting system.");
    system_reboot();
}
