#ifndef AUTARSYS_CHARSET_H
#define AUTARSYS_CHARSET_H

#include <stddef.h>
#include <stdint.h>

/* Map one Unicode scalar value to an internal Autarsys character code. */
uint8_t autarsys_code_from_unicode(uint32_t codepoint);

/* Decode and map one UTF-8 character. Returns 0 at string end; malformed
 * sequences map to '?' and consume one byte so the caller always advances. */
int autarsys_utf8_next_code(const char *text, uint8_t *code, size_t *consumed);

#endif
