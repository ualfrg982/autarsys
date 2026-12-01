#include <autarsys/command.h>
#include <autarsys/system_banner.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_info(const autarsys_command_context_t *context) {
    for (size_t i = 0; i < system_banner_line_count(); ++i) {
        if (command_context_should_cancel(context))
            return AUTARSYS_COMMAND_INTERRUPTED;
        terminal_write_console_line(system_banner_line(i));
    }
    return AUTARSYS_COMMAND_OK;
}
