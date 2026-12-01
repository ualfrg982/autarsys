#include <autarsys/command.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

#define HELP_LINE_CAPACITY 512u

static bool append_ascii(char *destination, size_t capacity, size_t *length,
                         const char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (*length + 1u >= capacity) return false;
        destination[(*length)++] = text[i];
    }
    destination[*length] = '\0';
    return true;
}

autarsys_command_result_t builtin_help(const autarsys_command_context_t *context) {
    const size_t count = command_registry_count();
    if (command_context_should_cancel(context)) return AUTARSYS_COMMAND_INTERRUPTED;
    if (count == 0) {
        terminal_write_console_line("No commands are registered.");
        return AUTARSYS_COMMAND_OK;
    }

    terminal_write_console_line("Available commands:");
    for (size_t i = 0; i < count; ++i) {
        if (command_context_should_cancel(context))
            return AUTARSYS_COMMAND_INTERRUPTED;
        const autarsys_command_definition_t *definition = command_registry_get(i);
        char line[HELP_LINE_CAPACITY];
        size_t length = 0;
        line[0] = '\0';
        if (definition == 0 ||
            !append_ascii(line, sizeof(line), &length, definition->syntax) ||
            !append_ascii(line, sizeof(line), &length, " - ") ||
            !append_ascii(line, sizeof(line), &length, definition->description)) {
            return AUTARSYS_COMMAND_INVALID_PARAMETER;
        }
        terminal_write_console_line(line);
    }
    return AUTARSYS_COMMAND_OK;
}
