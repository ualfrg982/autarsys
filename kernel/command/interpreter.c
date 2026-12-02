#include <autarsys/command.h>
#include <autarsys/command_interpreter.h>
#include <autarsys/terminal.h>

bool command_context_should_cancel(const autarsys_command_context_t *context) {
    return context != 0 && context->cancellation_requested != 0 &&
           context->cancellation_requested(context->cancellation_userdata);
}

bool command_interpreter_init(void) {
    command_registry_init();
    return true;
}

/* Returns false only when a command was cooperatively interrupted. */
static bool process_command_line(const uint32_t *line, size_t line_length,
                                 autarsys_command_cancel_callback_t cancel,
                                 void *cancel_userdata) {
    autarsys_text_span_t arguments[AUTARSYS_COMMAND_MAX_ARGUMENTS];
    autarsys_command_invocation_t invocation;
    const autarsys_command_parse_status_t parse_status = command_parse_line(
        line, line_length, &invocation, arguments,
        AUTARSYS_COMMAND_MAX_ARGUMENTS);

    if (parse_status == AUTARSYS_COMMAND_PARSE_EMPTY ||
        parse_status == AUTARSYS_COMMAND_PARSE_INVALID_INPUT) return true;

    const autarsys_command_definition_t *definition = command_registry_find(
        invocation.command_name.data, invocation.command_name.length);
    if (definition == 0) {
        terminal_write_console_line("Not a command.");
        return true;
    }

    if (parse_status == AUTARSYS_COMMAND_PARSE_TOO_MANY_ARGUMENTS ||
        invocation.argument_count < definition->minimum_arguments ||
        invocation.argument_count > definition->maximum_arguments) {
        terminal_write_console_line("Invalid parameter.");
        return true;
    }

    const autarsys_command_context_t context = {
        .invocation = &invocation,
        .cancellation_requested = cancel,
        .cancellation_userdata = cancel_userdata
    };
    autarsys_command_result_t result = command_context_should_cancel(&context)
        ? AUTARSYS_COMMAND_INTERRUPTED : definition->handler(&context);
    if (command_context_should_cancel(&context))
        result = AUTARSYS_COMMAND_INTERRUPTED;

    if (result == AUTARSYS_COMMAND_INTERRUPTED) {
        terminal_write_console_line("Process interrupted.");
        return false;
    } else if (result == AUTARSYS_COMMAND_INVALID_PARAMETER) {
        terminal_write_console_line("Invalid parameter.");
    }
    return true;
}

void command_interpreter_process(const uint32_t *line, size_t line_length,
                                 autarsys_command_cancel_callback_t cancel,
                                 void *cancel_userdata) {
    if (line == 0 && line_length != 0) return;

    size_t start = 0;
    for (size_t end = 0; end <= line_length; ++end) {
        if (end != line_length && line[end] != '\n') continue;

        if (!process_command_line(line == 0 ? 0 : &line[start], end - start,
                                  cancel, cancel_userdata)) return;
        start = end + 1u;
    }
}
