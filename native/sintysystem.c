/* Calls into the Sinty system library for Foundation programs. */

#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <sinty-system/v1.h>

#include "foundation/library.h"

#define SINTYSYSTEM_TEXT 256

/* Copies a text into a buffer the library can read as a C string. */
static int sintysystem_text(const fdn_string *value, char *out, size_t size) {
    if (value->length >= size || memchr(value->data, 0, value->length)) {
        return -1;
    }
    memcpy(out, value->data, value->length);
    out[value->length] = '\0';
    return 0;
}

static fdn_string sintysystem_owned(const char *source) {
    fdn_string value;
    const size_t length = strlen(source);
    char *copy = fdn_alloc(length + 1);
    size_t index;
    for (index = 0; index < length; ++index) {
        const unsigned char byte = (unsigned char)source[index];
        copy[index] = byte >= 0x80 ? '?' : (char)byte;
    }
    copy[length] = '\0';
    value.data = copy;
    value.length = length;
    value.owned = 1;
    return value;
}

int32_t sintysystem_clock(int32_t *synchronized) {
    SintyClockState state;
    const int code = sinty_time_clock(&state);
    if (code < 0) {
        return -code;
    }
    *synchronized = state.synchronized;
    return 0;
}

int32_t sintysystem_rtc_read(int64_t *year, int64_t *month, int64_t *day,
                             int64_t *hour, int64_t *minute,
                             int64_t *second) {
    SintyRtcTime moment;
    const int code = sinty_time_rtc_read(&moment);
    if (code < 0) {
        return -code;
    }
    *year = moment.year;
    *month = moment.month;
    *day = moment.day;
    *hour = moment.hour;
    *minute = moment.minute;
    *second = moment.second;
    return 0;
}

int32_t sintysystem_rtc_write(int64_t year, int64_t month, int64_t day,
                              int64_t hour, int64_t minute, int64_t second) {
    SintyRtcTime moment;
    int code;
    moment.year = (int32_t)year;
    moment.month = (int32_t)month;
    moment.day = (int32_t)day;
    moment.hour = (int32_t)hour;
    moment.minute = (int32_t)minute;
    moment.second = (int32_t)second;
    code = sinty_time_rtc_write(&moment);
    return code < 0 ? -code : 0;
}

int32_t sintysystem_service_control(const fdn_string *action,
                                    const fdn_string *unit) {
    char verb[SINTYSYSTEM_TEXT];
    char name[SINTYSYSTEM_TEXT];
    int code;
    if (sintysystem_text(action, verb, sizeof(verb)) != 0 ||
        sintysystem_text(unit, name, sizeof(name)) != 0) {
        return EINVAL;
    }
    code = sinty_service_control(verb, name);
    return code < 0 ? -code : 0;
}

fdn_string sintysystem_service_state(const fdn_string *unit, int32_t *code) {
    char name[SINTYSYSTEM_TEXT];
    char state[64];
    int result;
    *code = 0;
    if (sintysystem_text(unit, name, sizeof(name)) != 0) {
        *code = EINVAL;
        return fdn_string_static("", 0);
    }
    memset(state, 0, sizeof(state));
    result = sinty_service_state(name, state, sizeof(state));
    if (result < 0) {
        *code = -result;
        return fdn_string_static("", 0);
    }
    state[sizeof(state) - 1] = '\0';
    return sintysystem_owned(state);
}
