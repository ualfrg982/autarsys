#include <autarsys/command.h>
#include <autarsys/font.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_test(const autarsys_command_context_t *context) {
    uint8_t row[8];
    size_t used = 0;

    for (unsigned code = AUTARSYS_CHAR_A; code < AUTARSYS_CHAR_COUNT; ++code) {
        row[used++] = (uint8_t)code;
        if (used == sizeof(row)) {
            if (command_context_should_cancel(context))
                return AUTARSYS_COMMAND_INTERRUPTED;
            terminal_write_console_codes_line(row, used);
            used = 0;
        }
    }
    if (used != 0) {
        if (command_context_should_cancel(context))
            return AUTARSYS_COMMAND_INTERRUPTED;
        terminal_write_console_codes_line(row, used);
    }
    return AUTARSYS_COMMAND_OK;
}
