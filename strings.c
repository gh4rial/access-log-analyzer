#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "strings.h"

#define DEFAULT_STRING_CAPACITY 32
#define DEFAULT_STRING_ARRAY_CAPACITY 8
#define DEFAULT_STRING_VIEW_ARRAY_CAPACITY 8

#define string_view_from_strlit(strlit) (String_View){ .data = (strlit), .len = sizeof((strlit)) - 1 }

String string_copy_cstr(const char *cstr)
{
    String result = {0};
    string_append_many(&result, cstr, strlen(cstr));
    return result;
}

String_View string_view_from_parts(const char *data, size_t len)
{
    String_View result = {0};
    result.data = data;
    result.len = len;
    return result;
}

String_View string_view_from_cstr(const char *cstr)
{
    return string_view_from_parts(cstr, strlen(cstr));
}

void string_view_advance(String_View *str_view, size_t step)
{
    assert(step <= str_view->len);
    str_view->data += step;
    str_view->len -= step;
}

bool string_view_eq(String_View str_view, String_View other)
{
    if (str_view.len != other.len) {
        return false;
    }

    for (size_t i = 0; i < str_view.len; i++) {
        if (str_view.data[i] != other.data[i]) {
            return false;
        }
    }

    return true;
}

String_View string_view_trim_left(String_View str_view)
{
    String_View result = {0};
    size_t i = 0;
    for (; i < str_view.len; i++) {
        if (str_view.data[i] != ' ' && str_view.data[i] != '\t') {
            break;
        }
    }
    result.data = str_view.data + i;
    result.len = str_view.len - i;
    return result;
}

String_View string_view_slice(String_View str_view, size_t start, size_t end)
{
    assert(start <= end);
    assert(end <= str_view.len);

    String_View result = {0};
    result.data = str_view.data + start;
    result.len = end - start;
    return result;
}

String_View string_as_string_view(String str)
{
    String_View result = {0};
    result.data = str.items;
    result.len = str.len;
    return result;
}

bool string_reserve(String *str, size_t additional)
{
    if (!str) {
        return false;
    }

    if (str->len == SIZE_MAX) {
        return false;
    }

    if (additional > SIZE_MAX - str->len - 1) {
        return false;
    }

    size_t required = str->len + additional + 1;

    if (required <= str->cap) {
        return true;
    }

    size_t new_cap = (str->cap) ? str->cap : DEFAULT_STRING_CAPACITY;
    while (required > new_cap) {
        if (new_cap > SIZE_MAX / 2) {
            new_cap = required;
        } else {
            new_cap *= 2;
        }
    }

    char *new_data = realloc(str->items, new_cap);
    if (!new_data) {
        perror("realloc");
        return false;
    }

    str->items = new_data;
    str->cap = new_cap;

    return true;
}

bool string_append(String *str, char ch)
{
    if (!str) {
        return false;
    }

    if (str->len == SIZE_MAX) {
        return false;
    }

    if (!string_reserve(str, 1)) {
        return false;
    }

    str->items[str->len++] = ch;
    str->items[str->len] = '\0';

    return true;
}

// NOTE: cannot append string to itself
bool string_append_many(String *str, const char *append, size_t len)
{
    if (!str || !append) {
        return false;
    }

    if (!len) {
        return true;
    }

    if (!string_reserve(str, len)) {
        return false;
    }

    memcpy(&str->items[str->len], append, len);
    str->len += len;
    str->items[str->len] = '\0';

    return true;
}

bool string_view_to_string(String *str, String_View str_view)
{
    str->len = 0;
    return string_append_many(str, str_view.data, str_view.len);
}

void string_append_cstr(String *str, const char *cstr)
{
    string_append_many(str, cstr, strlen(cstr));
}

void string_append_string(String *str, String append)
{
    string_append_many(str, append.items, append.len);
}

String_View string_view_peek_till(String_View full, char till)
{
    String_View result = {0};
    result.data = full.data;
    size_t i = 0;
    for (; i < full.len; i++) {
        if (full.data[i] == till) {
            break;
        }
    }
    result.len = i;
    return result;
}

String_View string_view_peek_word(String_View full)
{
    String_View result = {0};

    result.data = full.data;
    size_t i = 0;
    for (; i < full.len; i++) {
        if (full.data[i] == ' ' || full.data[i] == '\t') {
            break;
        }
    }
    result.len = i;
    return result;
}

String_View string_view_take_word(String_View *full)
{
    String_View result = {0};
    *full = string_view_trim_left(*full);
    result.data = full->data;

    size_t i = 0;
    for (; i < full->len; i++) {
        if (isspace((unsigned char)full->data[i])) {
            break;
        }
    }

    result.len = i;
    full->data += i;
    full->len -= i;
    return result;
}

bool string_view_consume(String_View *str_view, char expected)
{
    if (!str_view || !str_view->len) {
        return false;
    }

    if (str_view->data[0] != expected) {
        return false;
    }

    string_view_advance(str_view, 1);

    return true;
}

String_View string_view_take_till(String_View *full, char till)
{
    String_View result = {0};
    result.data = full->data;
    size_t i = 0;
    for (; i < full->len; i++) {
        if (full->data[i] == till) {
            break;
        }
    }
    result.len = i;
    full->data += i;
    full->len -= i;
    return result;
}
