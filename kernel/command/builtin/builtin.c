#include <autarsys/command.h>
#include <autarsys/command_builtin.h>
#include "builtin_internal.h"

static const autarsys_command_definition_t definitions[] = {
    {"test", "test", "Prints the Autarsys character table.", 0, 0, builtin_test},
    {"say", "say [text]", "Repeats the supplied text.", 1,
     AUTARSYS_COMMAND_MAX_ARGUMENTS, builtin_say},
    {"clear", "clear", "Clears the visible terminal.", 0, 0, builtin_clear},
    {"color", "color [color]", "Changes the foreground color.", 1, 1, builtin_color},
    {"info", "info", "Displays the system banner.", 0, 0, builtin_info},
    {"help", "help", "Lists registered commands.", 0, 0, builtin_help},
    {"command", "command", "Prompts for a command name.", 0, 0, builtin_command},
    {"char", "char [character]", "Displays the internal name of a character.", 1, 1, builtin_char},
    {"reboot", "reboot", "Restarts the system.", 0, 0, builtin_reboot},
    {"record", "record", "Records the next submitted command sequence.", 0, 0, builtin_record},
    {"play", "play", "Executes the recorded command sequence.", 0, 0, builtin_play}
};

bool builtin_commands_init(void) {
    if (command_registry_count() != 0) return false;

    for (size_t i = 0; i < sizeof(definitions) / sizeof(definitions[0]); ++i) {
        if (!command_registry_register(&definitions[i])) {
            /* Initialization is all-or-nothing; startup will report the failure. */
            command_registry_init();
            return false;
        }
    }
    return true;
}
