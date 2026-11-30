#include <autarsys/command.h>
#include <autarsys/command_interpreter.h>
#include <autarsys/terminal.h>

bool command_interpreter_init(void) {
    command_registry_init();
    return true;
}

void command_interpreter_process(const uint32_t *line, size_t line_length) {
    autarsys_text_span_t arguments[AUTARSYS_COMMAND_MAX_ARGUMENTS];
    autarsys_command_invocation_t invocation;
    const autarsys_command_parse_status_t parse_status = command_parse_line(
        line, line_length, &invocation, arguments,
        AUTARSYS_COMMAND_MAX_ARGUMENTS);

    if (parse_status == AUTARSYS_COMMAND_PARSE_EMPTY ||
        parse_status == AUTARSYS_COMMAND_PARSE_INVALID_INPUT) return;

    const autarsys_command_definition_t *definition = command_registry_find(
        invocation.command_name.data, invocation.command_name.length);
    if (definition == 0) {
        terminal_write_console_line("Not a command.");
        return;
    }

    if (parse_status == AUTARSYS_COMMAND_PARSE_TOO_MANY_ARGUMENTS ||
        invocation.argument_count < definition->minimum_arguments ||
        invocation.argument_count > definition->maximum_arguments) {
        terminal_write_console_line("Invalid parameter.");
        return;
    }

    if (definition->handler(&invocation) != AUTARSYS_COMMAND_OK) {
        terminal_write_console_line("Invalid parameter.");
    }
}
