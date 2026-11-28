#include <stdatomic.h>
#include <autarsys/interrupts.h>
#include <autarsys/keyboard.h>
#include <autarsys/pic.h>
#include <autarsys/ps2.h>

static uint8_t queue[KEYBOARD_SCANCODE_QUEUE_CAPACITY];
static _Atomic uint32_t write_index;
static _Atomic uint32_t read_index;
static _Atomic uint32_t overflow_count;

void keyboard_init(void) {
    atomic_store_explicit(&write_index, 0, memory_order_relaxed);
    atomic_store_explicit(&read_index, 0, memory_order_relaxed);
    atomic_store_explicit(&overflow_count, 0, memory_order_relaxed);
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
