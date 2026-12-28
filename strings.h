#ifndef STRINGS_H
#define STRINGS_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    const char *data;
    size_t len;
} String_View;

typedef struct {
    char *items;
    size_t len;
    size_t cap;
} String;

String_View string_view_from_parts(const char *data, size_t len);
String_View string_view_from_cstr(const char *cstr);
void string_view_advance(String_View *str_view, size_t step);
bool string_view_to_string(String *str, String_View str_view);
bool string_view_eq(String_View str_view, String_View other);
bool string_view_consume(String_View *str_view, char expected);
String_View string_view_slice(String_View str_view, size_t start, size_t end);
String_View string_view_trim_left(String_View string_view);
String_View string_view_peek_till(String_View full, char till);
String_View string_view_take_word(String_View *full);
String_View string_view_peek_word(String_View full);
String_View string_view_take_till(String_View *full, char till);

String_View string_as_string_view(String str);
bool string_reserve(String *str, size_t additional);
bool string_append(String *str, char ch);
bool string_append_many(String *str, const char *append, size_t len);
void string_append_cstr(String *str, const char *cstr);
void string_append_string(String *str, String append);

#endif // STRINGS_H
