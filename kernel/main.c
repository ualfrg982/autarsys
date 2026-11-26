#include <stdint.h>
#include <autarsys/boot.h>
#include <autarsys/framebuffer.h>
#include <autarsys/serial.h>
#include <autarsys/terminal.h>

static __attribute__((noreturn)) void halt_forever(void) {
    for (;;) __asm__ volatile ("cli; hlt");
}

static __attribute__((noreturn)) void boot_error(const char *message) {
    serial_write("AUTARSYS: FATAL: ");
    serial_write(message);
    serial_write("\n");
    halt_forever();
}

void kmain(void) {
    serial_init();
    serial_write("AUTARSYS: kernel entry reached.\n");

    if (!LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision)) {
        boot_error("Limine base revision 3 is not supported.");
    }

    if (limine_framebuffer_request.response == 0 ||
        limine_framebuffer_request.response->framebuffer_count == 0) {
        boot_error("No framebuffer was provided by Limine.");
    }

    const struct limine_framebuffer *boot_fb =
        limine_framebuffer_request.response->framebuffers[0];

    if (!framebuffer_init(boot_fb)) {
        boot_error("Unsupported framebuffer. Expected 32-bpp RGB.");
    }
    if (!terminal_init()) {
        boot_error("Terminal initialisation failed.");
    }

    terminal_clear(COLOR_BLACK);
    terminal_set_colors(COLOR_CYAN, COLOR_BLACK);
    terminal_write_line("+----------------------------------------------+");
    terminal_write_line("|                 AUTARSYS 0.1                 |");
    terminal_write_line("|          A SMALL OPERATING SYSTEM            |");
    terminal_write_line("+----------------------------------------------+");
    terminal_write_line("");

    terminal_set_colors(COLOR_GREEN, COLOR_BLACK);
    terminal_write_line("KERNEL INITIALIZED");
    terminal_set_colors(COLOR_WHITE, COLOR_BLACK);
    terminal_write_line("Architecture : x86-64");
    terminal_write_line("Bootloader   : Limine");
    terminal_write_line("Filesystem   : AutarsysFS (planned)");
    terminal_write_line("Kernel mode  : single / monolithic");
    terminal_write_line("");

    terminal_set_colors(COLOR_AMBER, COLOR_BLACK);
    terminal_write_line("Milestone 0.1 reached.");
    terminal_set_colors(COLOR_GREY, COLOR_BLACK);
    terminal_write_line("Next: keyboard input, shell and memory manager.");
    terminal_write_line("");
    terminal_set_colors(COLOR_CYAN, COLOR_BLACK);
    terminal_write("autarsys> ");

    serial_write("AUTARSYS: framebuffer and terminal initialised.\n");
    serial_write("AUTARSYS: milestone 0.1 reached. CPU halted safely.\n");

    /* Keyboard polling and the real shell are the next milestone. */
    halt_forever();
}
