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
static autarsys_dead_key_t pending_dead_key;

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
            modifiers.alt = left_alt_down;
            return true;
        case KEY_RIGHT_ALT:
            right_alt_down = pressed;
            modifiers.altgr = right_alt_down;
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
    pending_dead_key = AUTARSYS_DEAD_KEY_NONE;
    scancode_set1_init();
}

static uint32_t compose_dead_key(autarsys_dead_key_t dead, uint32_t codepoint) {
    if (dead == AUTARSYS_DEAD_KEY_ACUTE) {
        switch (codepoint) {
            case 'a': return 0x00E1u; case 'e': return 0x00E9u;
            case 'i': return 0x00EDu; case 'o': return 0x00F3u;
            case 'u': return 0x00FAu; case 'A': return 0x00C1u;
            case 'E': return 0x00C9u; case 'I': return 0x00CDu;
            case 'O': return 0x00D3u; case 'U': return 0x00DAu;
            default: return 0;
        }
    }
    if (dead == AUTARSYS_DEAD_KEY_DIAERESIS) {
        if (codepoint == 'u') return 0x00FCu;
        if (codepoint == 'U') return 0x00DCu;
    }
    return 0;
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
        if (update_modifier(&transition)) continue;
        if (!transition.pressed) continue;

        if (!autarsys_keymap_translate(AUTARSYS_KEYBOARD_LAYOUT_DEFAULT,
                                      transition.key, &modifiers, event)) {
            /* A pressed non-modifier with no mapping cancels composition. */
            pending_dead_key = AUTARSYS_DEAD_KEY_NONE;
            continue;
        }
        if (event->type == AUTARSYS_KEY_EVENT_DEAD_KEY) {
            pending_dead_key = event->dead_key;
            continue;
        }
        if (pending_dead_key != AUTARSYS_DEAD_KEY_NONE) {
            const autarsys_dead_key_t pending = pending_dead_key;
            pending_dead_key = AUTARSYS_DEAD_KEY_NONE;
            if (event->type == AUTARSYS_KEY_EVENT_BACKSPACE) continue;
            if (event->type == AUTARSYS_KEY_EVENT_CHARACTER) {
                const uint32_t composed = compose_dead_key(pending,
                                                           event->codepoint);
                if (composed != 0) event->codepoint = composed;
            }
        }
        return true;
    }
    return false;
}

void keyboard_discard_pending_events(void) {
    autarsys_key_event_t discarded;
    while (keyboard_try_get_event(&discarded)) {
        /* Consuming the event also keeps modifier/dead-key state synchronized. */
    }
    pending_dead_key = AUTARSYS_DEAD_KEY_NONE;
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
