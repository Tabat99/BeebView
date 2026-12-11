#include "viewbbc/ruler.h"

#include <string.h>

uint32_t viewbbc_ruler_display_char(const ViewBBCRuler *ruler, size_t column) {
    if (column >= ruler->length) return ' ';
    if (column == ruler->length - 1u) return '<';
    if (column == ruler->left && ruler->pattern && ruler->pattern[column] == '>') return '>';
    if (ruler->pattern)
        return column < strlen(ruler->pattern) && ruler->pattern[column] == '*' ? '*' : '.';
    return (column + 1u) % 8u == 0u ? '*' : '.';
}

int viewbbc_ruler_find_tab(const ViewBBCRuler *ruler, size_t column, size_t *column_out) {
    if (!column_out || ruler->length == 0u || column >= ruler->length - 1u) return 0;
    for (size_t next = column + 1u; next < ruler->length - 1u; ++next) {
        if (next >= ruler->left && viewbbc_ruler_display_char(ruler, next) == '*') {
            *column_out = next;
            return 1;
        }
    }
    return 0;
}

uint32_t viewbbc_ruler_char_at(size_t column) {
    const ViewBBCRuler ruler = {VIEWBBC_RULER_WIDTH, 0, NULL};
    return viewbbc_ruler_display_char(&ruler, column);
}

int viewbbc_ruler_next_tab_stop(size_t column, size_t *column_out) {
    const ViewBBCRuler ruler = {VIEWBBC_RULER_WIDTH, 0, NULL};
    return viewbbc_ruler_find_tab(&ruler, column, column_out);
}
