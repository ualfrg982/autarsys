#include <autarsys/command.h>
#include <autarsys/system_banner.h>
#include "builtin_internal.h"

autarsys_command_result_t builtin_info(const autarsys_command_invocation_t *invocation) {
    (void)invocation;
    system_banner_write_console();
    return AUTARSYS_COMMAND_OK;
}
