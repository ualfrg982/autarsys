#include <stdatomic.h>
#include <autarsys/config.h>
#include <autarsys/interrupts.h>
#include <autarsys/keyboard.h>
#include <autarsys/pic.h>
#include <autarsys/ps2.h>
#include <autarsys/scancode_set1.h>

static uint8_t queue[KEYBOARD_SCANCODE_QUEUE_CAPACITY];
static _Atomic uint32_t write_index;
static _Atomic uint32_t read_index;
static _Atomic uint32_t overflow_count;
static autarsys_key_modifiers_t modifiers;
static bool caps_key_down;
static bool left_shift_down;
static bool right_shift_down;
static bool left_ctrl_down;
static bool right_ctrl_down;
static bool left_alt_down;
static bool right_alt_down;

static bool update_modifier(const autarsys_key_transition_t *transition) {
    const bool pressed = transition->pressed != 0;
    switch (transition->key) {
        case KEY_LEFT_SHIFT:
            left_shift_down = pressed;
            modifiers.shift = left_shift_down || right_shift_down;
            return true;
        case KEY_RIGHT_SHIFT:
            right_shift_down = pressed;
            modifiers.shift = left_shift_down || right_shift_down;
            return true;
        case KEY_CAPS_LOCK:
            if (pressed && !caps_key_down) modifiers.caps_lock = !modifiers.caps_lock;
            caps_key_down = pressed;
            return true;
        case KEY_LEFT_CTRL:
            left_ctrl_down = pressed;
            modifiers.ctrl = left_ctrl_down || right_ctrl_down;
            return true;
        case KEY_RIGHT_CTRL:
            right_ctrl_down = pressed;
            modifiers.ctrl = left_ctrl_down || right_ctrl_down;
            return true;
        case KEY_LEFT_ALT:
            left_alt_down = pressed;
            modifiers.alt = left_alt_down || right_alt_down;
            return true;
        case KEY_RIGHT_ALT:
            right_alt_down = pressed;
            modifiers.alt = left_alt_down || right_alt_down;
            return true;
        default:
            return false;
    }
}

void keyboard_init(void) {
    atomic_store_explicit(&write_index, 0, memory_order_relaxed);
    atomic_store_explicit(&read_index, 0, memory_order_relaxed);
    atomic_store_explicit(&overflow_count, 0, memory_order_relaxed);
    modifiers = (autarsys_key_modifiers_t){0};
    caps_key_down = false;
    left_shift_down = false;
    right_shift_down = false;
    left_ctrl_down = false;
    right_ctrl_down = false;
    left_alt_down = false;
    right_alt_down = false;
    scancode_set1_init();
}

bool keyboard_try_pop_scancode(uint8_t *scancode) {
    if (scancode == 0) return false;

    const uint32_t read = atomic_load_explicit(&read_index, memory_order_relaxed);
    const uint32_t write = atomic_load_explicit(&write_index, memory_order_acquire);
    if (read == write) return false;

    *scancode = queue[read & (KEYBOARD_SCANCODE_QUEUE_CAPACITY - 1u)];
    atomic_store_explicit(&read_index, read + 1u, memory_order_release);
    return true;
}

bool keyboard_try_get_event(autarsys_key_event_t *event) {
    if (event == 0) return false;

    uint8_t scancode;
    while (keyboard_try_pop_scancode(&scancode)) {
        autarsys_key_transition_t transition;
        if (!scancode_set1_feed(scancode, &transition)) continue;
        if (update_modifier(&transition) || !transition.pressed) continue;
        if (autarsys_keymap_translate(AUTARSYS_KEYBOARD_LAYOUT_DEFAULT,
                                     transition.key, &modifiers, event)) {
            return true;
        }
    }
    return false;
}

uint32_t keyboard_scancode_overflow_count(void) {
    return atomic_load_explicit(&overflow_count, memory_order_relaxed);
}

void keyboard_irq1_handler(void) {
    uint8_t scancode;
    if (ps2_keyboard_read_scancode(&scancode)) {
        const uint32_t write = atomic_load_explicit(&write_index, memory_order_relaxed);
        const uint32_t read = atomic_load_explicit(&read_index, memory_order_acquire);
        if ((uint32_t)(write - read) < KEYBOARD_SCANCODE_QUEUE_CAPACITY) {
            queue[write & (KEYBOARD_SCANCODE_QUEUE_CAPACITY - 1u)] = scancode;
            atomic_store_explicit(&write_index, write + 1u, memory_order_release);
        } else {
            atomic_fetch_add_explicit(&overflow_count, 1u, memory_order_relaxed);
        }
    }
    pic_send_eoi(1u);
}
