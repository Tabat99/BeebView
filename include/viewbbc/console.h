#ifndef VIEWBBC_CONSOLE_H
#define VIEWBBC_CONSOLE_H

#include <stddef.h>

#define VIEWBBC_CONSOLE_MAX_LINES 512
#define VIEWBBC_CONSOLE_LINE_MAX 255

typedef struct {
    size_t first;
    size_t count;
    size_t highlight_prefix[VIEWBBC_CONSOLE_MAX_LINES];
    char lines[VIEWBBC_CONSOLE_MAX_LINES][VIEWBBC_CONSOLE_LINE_MAX + 1];
} ViewBBCConsole;

void viewbbc_console_clear(ViewBBCConsole *console);
int viewbbc_console_add(ViewBBCConsole *console, const char *text);
int viewbbc_console_add_highlighted(ViewBBCConsole *console, const char *text, size_t prefix);
size_t viewbbc_console_highlight_prefix(const ViewBBCConsole *console, size_t index);
int viewbbc_console_addf(ViewBBCConsole *console, const char *format, ...);
const char *viewbbc_console_line(const ViewBBCConsole *console, size_t index);
int viewbbc_console_remove_last(ViewBBCConsole *console);

#endif
