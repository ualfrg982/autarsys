#include <stdint.h>
#include <autarsys/boot.h>
#include <autarsys/framebuffer.h>
#include <autarsys/interrupts.h>
#include <autarsys/keyboard.h>
#include <autarsys/pic.h>
#include <autarsys/ps2.h>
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

static void serial_write_scancode(uint8_t scancode) {
    static const char hex[] = "0123456789ABCDEF";
    serial_write("Keyboard scancode: 0x");
    serial_write_char(hex[(scancode >> 4) & 0x0Fu]);
    serial_write_char(hex[scancode & 0x0Fu]);
    serial_write("\n");
}

static __attribute__((noreturn)) void keyboard_loop(void) {
    for (;;) {
        uint8_t scancode;
        /* STI delays recognition until after the following HLT instruction. */
        __asm__ volatile ("cli" : : : "memory");
        if (keyboard_try_pop_scancode(&scancode)) {
            __asm__ volatile ("sti" : : : "memory");
            serial_write_scancode(scancode);
        } else {
            __asm__ volatile ("sti; hlt" : : : "memory");
        }
    }
}

void kmain(void) {
    __asm__ volatile ("cli" : : : "memory");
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

    terminal_clear();
    terminal_set_foreground(AUTARSYS_COLOR_CYAN);
    terminal_write_line("+--------------------------------------+");
    terminal_write_line("|             AUTARSYS 0.1             |");
    terminal_write_line("|       A SMALL OPERATING SYSTEM       |");
    terminal_write_line("+--------------------------------------+");
    terminal_write_line("");

    terminal_set_foreground(AUTARSYS_COLOR_GREEN);
    terminal_write_line("KERNEL INITIALIZED");
    terminal_set_foreground(AUTARSYS_COLOR_WHITE);
    terminal_write_line("Architecture : x86-64");
    terminal_write_line("Bootloader   : Limine");
    terminal_write_line("Filesystem   : AutarsysFS (planned)");
    terminal_write_line("Kernel mode  : single / monolithic");
    terminal_write_line("");

    terminal_set_foreground(AUTARSYS_COLOR_YELLOW);
    terminal_write_line("Milestone 0.1 reached.");
    terminal_set_foreground(AUTARSYS_COLOR_WHITE);
    terminal_write_line("Next: keyboard input, shell and memory manager.");
    terminal_write_line("");
    terminal_set_foreground(AUTARSYS_COLOR_CYAN);
    terminal_write("autarsys> ");

    serial_write("AUTARSYS: framebuffer and terminal initialised.\n");
    idt_init();
    if (!idt_set_handler(IRQ1_KEYBOARD_VECTOR, keyboard_irq1_entry)) {
        boot_error("Could not install keyboard interrupt gate.");
    }
    pic_init();
    keyboard_init();
    if (!ps2_keyboard_init()) {
        boot_error("PS/2 controller initialisation failed; IRQ1 remains masked.");
    }
    pic_unmask_irq(1u);
    serial_write("AUTARSYS: IDT/PIC ready; PS/2 Set 1 scancode input enabled.\n");
    serial_write("AUTARSYS: type in the QEMU window to report keyboard bytes.\n");
    keyboard_loop();
}
