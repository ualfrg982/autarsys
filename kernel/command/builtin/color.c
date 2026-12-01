#include <autarsys/command.h>
#include <autarsys/graphics.h>
#include <autarsys/terminal.h>
#include "builtin_internal.h"

struct named_color {
    const char *name;
    autarsys_color_t color;
};

static const struct named_color colors[] = {
    {"white", AUTARSYS_COLOR_WHITE},
    {"red", AUTARSYS_COLOR_RED},
    {"green", AUTARSYS_COLOR_GREEN},
    {"blue", AUTARSYS_COLOR_BLUE},
    {"yellow", AUTARSYS_COLOR_YELLOW},
    {"magenta", AUTARSYS_COLOR_MAGENTA},
    {"cyan", AUTARSYS_COLOR_CYAN}
};

static bool span_equals_ascii(autarsys_text_span_t span, const char *text) {
    size_t i = 0;
    while (i < span.length && text[i] != '\0') {
        if (span.data[i] > 0x7fu || span.data[i] != (uint8_t)text[i]) return false;
        ++i;
    }
    return i == span.length && text[i] == '\0';
}

autarsys_command_result_t builtin_color(const autarsys_command_context_t *context) {
    const autarsys_command_invocation_t *invocation = context->invocation;
    if (invocation->argument_count != 1) return AUTARSYS_COMMAND_INVALID_PARAMETER;

    const autarsys_text_span_t argument = invocation->arguments[0];
    for (size_t i = 0; i < sizeof(colors) / sizeof(colors[0]); ++i) {
        if (span_equals_ascii(argument, colors[i].name)) {
            if (command_context_should_cancel(context))
                return AUTARSYS_COMMAND_INTERRUPTED;
            terminal_set_foreground(colors[i].color);
            return AUTARSYS_COMMAND_OK;
        }
    }
    return AUTARSYS_COMMAND_INVALID_PARAMETER;
}
