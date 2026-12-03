#ifndef AUTARSYS_COMMAND_H
#define AUTARSYS_COMMAND_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef AUTARSYS_COMMAND_REGISTRY_CAPACITY
#define AUTARSYS_COMMAND_REGISTRY_CAPACITY 32u
#endif

/* A bounded input line cannot contain more than this many non-empty tokens. */
#define AUTARSYS_COMMAND_MAX_ARGUMENTS 128u

typedef struct {
    const uint32_t *data;
    size_t length;
} autarsys_text_span_t;

typedef struct {
    autarsys_text_span_t command_name;
    const autarsys_text_span_t *arguments;
    size_t argument_count;
    /* Argument bytes/code points as typed, with internal whitespace preserved. */
    autarsys_text_span_t argument_text;
} autarsys_command_invocation_t;

typedef enum {
    AUTARSYS_COMMAND_OK,
    AUTARSYS_COMMAND_INVALID_PARAMETER,
    AUTARSYS_COMMAND_INTERRUPTED
} autarsys_command_result_t;

typedef bool (*autarsys_command_cancel_callback_t)(void *userdata);
typedef void (*autarsys_command_record_callback_t)(void *userdata);
typedef bool (*autarsys_command_play_callback_t)(void *userdata);

typedef struct {
    const autarsys_command_invocation_t *invocation;
    autarsys_command_cancel_callback_t cancellation_requested;
    void *cancellation_userdata;
    autarsys_command_record_callback_t request_recording;
    autarsys_command_play_callback_t request_playback;
    void *command_control_userdata;
} autarsys_command_context_t;

bool command_context_should_cancel(const autarsys_command_context_t *context);
void command_context_request_recording(const autarsys_command_context_t *context);
bool command_context_request_playback(const autarsys_command_context_t *context);

typedef autarsys_command_result_t (*autarsys_command_handler_t)(
    const autarsys_command_context_t *context);

typedef struct {
    const char *name;
    const char *syntax;
    const char *description;
    size_t minimum_arguments;
    size_t maximum_arguments;
    autarsys_command_handler_t handler;
} autarsys_command_definition_t;

typedef enum {
    AUTARSYS_COMMAND_PARSE_READY,
    AUTARSYS_COMMAND_PARSE_EMPTY,
    AUTARSYS_COMMAND_PARSE_TOO_MANY_ARGUMENTS,
    AUTARSYS_COMMAND_PARSE_INVALID_INPUT
} autarsys_command_parse_status_t;

/* Initializes an empty static registry. Definitions must have static lifetime. */
void command_registry_init(void);
bool command_registry_register(const autarsys_command_definition_t *definition);
size_t command_registry_count(void);
const autarsys_command_definition_t *command_registry_get(size_t index);
const autarsys_command_definition_t *command_registry_find(
    const uint32_t *name, size_t length);
bool command_registry_contains(const uint32_t *name, size_t length);

/*
 * Token spans refer to line and remain valid only while line remains alive.
 * Only ASCII space and tab separate tokens; quotes and escapes are literal.
 */
autarsys_command_parse_status_t command_parse_line(
    const uint32_t *line, size_t line_length,
    autarsys_command_invocation_t *invocation,
    autarsys_text_span_t *argument_storage, size_t argument_capacity);

#endif
