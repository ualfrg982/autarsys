#include <autarsys/system_banner.h>
#include <autarsys/terminal.h>

static const char *const banner_lines[] = {
    "+----------------------------------+",
    "|    Autarsys 0.1                  |",
    "|                  by ualfrg982    |",
    "+----------------------------------+"
};

void system_banner_write_system(void) {
    for (size_t i = 0; i < sizeof(banner_lines) / sizeof(banner_lines[0]); ++i)
        terminal_write_system_line(banner_lines[i]);
}

void system_banner_write_console(void) {
    for (size_t i = 0; i < sizeof(banner_lines) / sizeof(banner_lines[0]); ++i)
        terminal_write_console_line(banner_lines[i]);
}
