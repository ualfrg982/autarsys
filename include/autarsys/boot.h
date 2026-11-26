#ifndef AUTARSYS_BOOT_H
#define AUTARSYS_BOOT_H

#include <stdint.h>
#include <limine.h>

extern volatile uint64_t limine_base_revision[3];
extern volatile struct limine_framebuffer_request limine_framebuffer_request;

#endif
