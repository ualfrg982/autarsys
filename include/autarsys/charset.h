#ifndef AUTARSYS_CHARSET_H
#define AUTARSYS_CHARSET_H

#include <stddef.h>
#include <stdint.h>

/* Map one Unicode scalar value to an internal Autarsys character code. */
uint8_t autarsys_code_from_unicode(uint32_t codepoint);

/* Return nonzero only when the code point has an explicit charset mapping. */
int autarsys_try_code_from_unicode(uint32_t codepoint, uint8_t *code);
/* Return the symbolic name for an internal character code, or NULL if invalid. */
const char *autarsys_char_name(uint8_t code);

/* Decode and map one UTF-8 character. Returns 0 at string end; malformed
 * sequences map to '?' and consume one byte so the caller always advances. */
int autarsys_utf8_next_code(const char *text, uint8_t *code, size_t *consumed);

#endif
