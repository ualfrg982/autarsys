#include <autarsys/command.h>

static bool separator(uint32_t codepoint) {
    return codepoint == 0x20u || codepoint == 0x09u;
}

static size_t skip_separators(const uint32_t *line, size_t length, size_t index) {
    while (index < length && separator(line[index])) ++index;
    return index;
}

autarsys_command_parse_status_t command_parse_line(
    const uint32_t *line, size_t line_length,
    autarsys_command_invocation_t *invocation,
    autarsys_text_span_t *argument_storage, size_t argument_capacity) {
    if (invocation == 0 || (line == 0 && line_length != 0) ||
        (argument_storage == 0 && argument_capacity != 0)) {
        return AUTARSYS_COMMAND_PARSE_INVALID_INPUT;
    }

    invocation->command_name = (autarsys_text_span_t){0};
    invocation->arguments = argument_storage;
    invocation->argument_count = 0;
    invocation->argument_text = (autarsys_text_span_t){0};
    if (line_length == 0) return AUTARSYS_COMMAND_PARSE_EMPTY;

    size_t index = skip_separators(line, line_length, 0);
    if (index == line_length) return AUTARSYS_COMMAND_PARSE_EMPTY;

    const size_t command_start = index;
    while (index < line_length && !separator(line[index])) ++index;
    invocation->command_name.data = &line[command_start];
    invocation->command_name.length = index - command_start;

    size_t first_argument = line_length;
    size_t last_argument_end = line_length;
    bool too_many = false;
    for (;;) {
        index = skip_separators(line, line_length, index);
        if (index == line_length) break;

        const size_t start = index;
        while (index < line_length && !separator(line[index])) ++index;
        if (first_argument == line_length) first_argument = start;
        last_argument_end = index;

        if (invocation->argument_count < argument_capacity) {
            argument_storage[invocation->argument_count] = (autarsys_text_span_t) {
                .data = &line[start], .length = index - start
            };
            ++invocation->argument_count;
        } else {
            too_many = true;
        }
    }

    if (!too_many && invocation->argument_count != 0) {
        invocation->argument_text.data = &line[first_argument];
        invocation->argument_text.length = last_argument_end - first_argument;
    }
    return too_many ? AUTARSYS_COMMAND_PARSE_TOO_MANY_ARGUMENTS
                    : AUTARSYS_COMMAND_PARSE_READY;
}
