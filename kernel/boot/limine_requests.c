#include <stdint.h>
#include <limine.h>

/* Limine only scans between these markers when using modern request revisions. */
__attribute__((used, section(".limine_requests_start"), aligned(8)))
static volatile uint64_t requests_start_marker[4] = LIMINE_REQUESTS_START_MARKER;

/* Request protocol base revision 3. The bootloader sets element 2 to zero
 * when it supports the requested revision. */
__attribute__((used, section(".limine_requests"), aligned(8)))
volatile uint64_t limine_base_revision[3] = LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests"), aligned(8)))
volatile struct limine_framebuffer_request limine_framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_end"), aligned(8)))
static volatile uint64_t requests_end_marker[2] = LIMINE_REQUESTS_END_MARKER;
