#ifndef VIEWBBC_RULER_H
#define VIEWBBC_RULER_H

#include <stddef.h>
#include <stdint.h>

#define VIEWBBC_RULER_WIDTH 74u

typedef struct {
    size_t length;
    size_t left;
    const char *pattern;
} ViewBBCRuler;

uint32_t viewbbc_ruler_display_char(const ViewBBCRuler *ruler, size_t column);
int viewbbc_ruler_find_tab(const ViewBBCRuler *ruler, size_t column, size_t *column_out);

/* Return the display character for a zero-based ruler column. */
uint32_t viewbbc_ruler_char_at(size_t column);

/* Find the next '*' tab stop strictly to the right of column. */
int viewbbc_ruler_next_tab_stop(size_t column, size_t *column_out);

#endif
