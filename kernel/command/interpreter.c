#include <autarsys/command.h>
#include <autarsys/command_interpreter.h>
#include <autarsys/terminal.h>

static uint32_t recorded_commands[AUTARSYS_TERMINAL_INPUT_CAPACITY];
static size_t recorded_length;
static bool has_recorded_commands;
static bool record_next_input;
static bool playback_active;

struct interpreter_execution {
    autarsys_command_cancel_callback_t cancel;
    void *cancel_userdata;
    bool playback_requested;
};

static bool execution_cancel_requested(void *userdata) {
    struct interpreter_execution *execution = userdata;
    return execution->cancel != 0 &&
           execution->cancel(execution->cancel_userdata);
}

static void arm_recording(void *userdata) {
    (void)userdata;
    record_next_input = true;
}

static bool request_playback(void *userdata) {
    struct interpreter_execution *execution = userdata;
    if (!has_recorded_commands) return false;
    /* A recorded `play` is a no-op while replay is already in progress. */
    if (!playback_active) execution->playback_requested = true;
    return true;
}

bool command_context_should_cancel(const autarsys_command_context_t *context) {
    return context != 0 && context->cancellation_requested != 0 &&
           context->cancellation_requested(context->cancellation_userdata);
}

void command_context_request_recording(const autarsys_command_context_t *context) {
    if (context != 0 && context->request_recording != 0)
        context->request_recording(context->command_control_userdata);
}

bool command_context_request_playback(const autarsys_command_context_t *context) {
    return context != 0 && context->request_playback != 0 &&
           context->request_playback(context->command_control_userdata);
}

bool command_interpreter_init(void) {
    command_registry_init();
    recorded_length = 0;
    has_recorded_commands = false;
    record_next_input = false;
    playback_active = false;
    return true;
}

/* Returns false only when a command was cooperatively interrupted. */
static bool process_command_line(const uint32_t *line, size_t line_length,
                                 struct interpreter_execution *execution) {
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
        .cancellation_requested = execution_cancel_requested,
        .cancellation_userdata = execution,
        .request_recording = arm_recording,
        .request_playback = request_playback,
        .command_control_userdata = execution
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

static bool has_nonempty_command(const uint32_t *line, size_t line_length) {
    for (size_t i = 0; i < line_length; ++i) {
        if (line[i] != '\n' && line[i] != ' ' && line[i] != '\t')
            return true;
    }
    return false;
}

static bool process_sequence(const uint32_t *line, size_t line_length,
                             struct interpreter_execution *execution) {
    size_t start = 0;
    for (size_t end = 0; end <= line_length; ++end) {
        if (end != line_length && line[end] != '\n') continue;

        execution->playback_requested = false;
        if (!process_command_line(line == 0 ? 0 : &line[start], end - start,
                                  execution)) return false;

        if (execution->playback_requested && has_recorded_commands &&
            !playback_active) {
            execution->playback_requested = false;
            playback_active = true;
            const bool completed = process_sequence(recorded_commands,
                                                   recorded_length, execution);
            playback_active = false;
            if (!completed) return false;
        }
        start = end + 1u;
    }
    return true;
}

void command_interpreter_process(const uint32_t *line, size_t line_length,
                                 autarsys_command_cancel_callback_t cancel,
                                 void *cancel_userdata) {
    if (line == 0 && line_length != 0) return;

    if (record_next_input && line_length <= AUTARSYS_TERMINAL_INPUT_CAPACITY &&
        has_nonempty_command(line, line_length)) {
        for (size_t i = 0; i < line_length; ++i)
            recorded_commands[i] = line[i];
        recorded_length = line_length;
        has_recorded_commands = true;
        record_next_input = false;
    }

    struct interpreter_execution execution = {
        .cancel = cancel,
        .cancel_userdata = cancel_userdata,
        .playback_requested = false
    };
    (void)process_sequence(line, line_length, &execution);
}
