#include <autarsys/system_banner.h>
#include <autarsys/terminal.h>

static const char *const banner_lines[] = {
    "-----#-----#     #-#######----#-----######---#####-#   #--#####--",
    "----# #----#     #----#------# #----#     #-#-------# #--#-------",
    "---#   #---#     #----#-----#   #---######---#####---#----#####--",
    "--#######--#     #----#----#######--#     #-------#--#---------#-",
    "-#       #--#####-----#---#       #-#     #-######---#---######--",
    "-----------------------------------------------------------------",
    "0.1 - by ualfrg982"
};

size_t system_banner_line_count(void) {
    return sizeof(banner_lines) / sizeof(banner_lines[0]);
}

const char *system_banner_line(size_t index) {
    return index < system_banner_line_count() ? banner_lines[index] : 0;
}

void system_banner_write_system(void) {
    for (size_t i = 0; i < system_banner_line_count(); ++i)
        terminal_write_system_line(system_banner_line(i));
}

void system_banner_write_console(void) {
    for (size_t i = 0; i < system_banner_line_count(); ++i)
        terminal_write_console_line(system_banner_line(i));
}
