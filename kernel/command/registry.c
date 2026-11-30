#include <autarsys/command.h>

static autarsys_command_definition_t registry[AUTARSYS_COMMAND_REGISTRY_CAPACITY];
static size_t registry_length;

static bool ascii_name_valid(const char *name) {
    if (name == 0 || name[0] < 'a' || name[0] > 'z') return false;
    for (size_t i = 1; name[i] != '\0'; ++i) {
        const char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
              c == '_' || c == '-')) return false;
    }
    return true;
}

static bool ascii_strings_equal(const char *left, const char *right) {
    size_t i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        if (left[i] != right[i]) return false;
        ++i;
    }
    return left[i] == right[i];
}

void command_registry_init(void) {
    registry_length = 0;
}

bool command_registry_register(const autarsys_command_definition_t *definition) {
    if (definition == 0 || !ascii_name_valid(definition->name) ||
        definition->syntax == 0 || definition->syntax[0] == '\0' ||
        definition->description == 0 || definition->description[0] == '\0' ||
        definition->handler == 0 ||
        definition->minimum_arguments > definition->maximum_arguments ||
        definition->maximum_arguments > AUTARSYS_COMMAND_MAX_ARGUMENTS ||
        registry_length >= AUTARSYS_COMMAND_REGISTRY_CAPACITY) return false;

    for (size_t i = 0; i < registry_length; ++i) {
        if (ascii_strings_equal(registry[i].name, definition->name)) return false;
    }

    registry[registry_length++] = *definition;
    return true;
}

size_t command_registry_count(void) {
    return registry_length;
}

const autarsys_command_definition_t *command_registry_get(size_t index) {
    return index < registry_length ? &registry[index] : 0;
}

const autarsys_command_definition_t *command_registry_find(
    const uint32_t *name, size_t length) {
    if (name == 0 || length == 0) return 0;

    for (size_t i = 0; i < registry_length; ++i) {
        const char *registered_name = registry[i].name;
        size_t j = 0;
        while (j < length && registered_name[j] != '\0' &&
               name[j] <= 0x7fu && (uint32_t)(uint8_t)registered_name[j] == name[j]) {
            ++j;
        }
        if (j == length && registered_name[j] == '\0') return &registry[i];
    }
    return 0;
}

bool command_registry_contains(const uint32_t *name, size_t length) {
    return command_registry_find(name, length) != 0;
}
