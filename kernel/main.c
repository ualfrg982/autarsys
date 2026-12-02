#include <stdint.h>
#include <autarsys/boot.h>
#include <autarsys/command_builtin.h>
#include <autarsys/command_interpreter.h>
#include <autarsys/framebuffer.h>
#include <autarsys/interrupts.h>
#include <autarsys/keyboard.h>
#include <autarsys/pic.h>
#include <autarsys/ps2.h>
#include <autarsys/serial.h>
#include <autarsys/system_banner.h>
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

struct command_cancellation_state {
    bool escape_requested;
};

static bool poll_command_cancellation(void *userdata) {
    struct command_cancellation_state *state = userdata;
    autarsys_key_event_t event;
    while (keyboard_try_get_event(&event)) {
        if (event.type == AUTARSYS_KEY_EVENT_ESCAPE)
            state->escape_requested = true;
        /* All other input is intentionally discarded during command execution. */
    }
    return state->escape_requested;
}

static void handle_key_event(const autarsys_key_event_t *event) {
    switch (event->type) {
        case AUTARSYS_KEY_EVENT_CHARACTER:
            (void)terminal_input_character(event->codepoint);
            break;
        case AUTARSYS_KEY_EVENT_ENTER:
        {
            uint32_t line[AUTARSYS_TERMINAL_INPUT_CAPACITY];
            size_t line_length;
            if (terminal_input_submit(line, AUTARSYS_TERMINAL_INPUT_CAPACITY,
                                      &line_length)) {
                struct command_cancellation_state cancellation = {false};
                command_interpreter_process(line, line_length,
                                            poll_command_cancellation,
                                            &cancellation);
                keyboard_discard_pending_events();
                terminal_begin_input();
            }
            break;
        }
        case AUTARSYS_KEY_EVENT_LINE_BREAK:
            /* Shift+Enter separates queued commands without submitting them. */
            terminal_input_line_break();
            break;
        case AUTARSYS_KEY_EVENT_BACKSPACE:
            terminal_input_backspace();
            break;
        case AUTARSYS_KEY_EVENT_ESCAPE:
            /* Escape is reserved for command cancellation; idle Escape is ignored. */
            break;
        default:
            break;
    }
}

static __attribute__((noreturn)) void keyboard_loop(void) {
    for (;;) {
        autarsys_key_event_t event;
        __asm__ volatile ("cli" : : : "memory");
        while (keyboard_try_get_event(&event)) {
            __asm__ volatile ("sti" : : : "memory");
            handle_key_event(&event);
            __asm__ volatile ("cli" : : : "memory");
        }
        /* STI delays IRQ recognition through HLT, closing the check/sleep race. */
        __asm__ volatile ("sti; hlt" : : : "memory");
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
    if (!command_interpreter_init()) {
        boot_error("Command interpreter initialisation failed.");
    }
    if (!builtin_commands_init()) {
        boot_error("Built-in command registration failed.");
    }

    terminal_clear();
    terminal_set_foreground(AUTARSYS_COLOR_BLUE);
    system_banner_write_system();
    terminal_write_system_line("");

    terminal_set_foreground(AUTARSYS_COLOR_GREEN);
    terminal_write_system_line("KERNEL INITIALIZED");
    terminal_write_system_line("Architecture : x86-64");
    terminal_write_system_line("Bootloader   : Limine");
    terminal_write_system_line("Filesystem   : AutarsysFS (planned)");
    terminal_write_system_line("Kernel mode  : single / monolithic");
    terminal_write_system_line("");

    terminal_set_foreground(AUTARSYS_COLOR_YELLOW);
    terminal_write_system_line("Milestone 0.1 reached.");
    terminal_write_system_line("Next: shell and memory manager.");
    terminal_write_system_line("");
    terminal_set_foreground(AUTARSYS_COLOR_WHITE);
    terminal_begin_input();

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
    serial_write("AUTARSYS: keyboard input is connected to the terminal.\n");
    keyboard_loop();
}
