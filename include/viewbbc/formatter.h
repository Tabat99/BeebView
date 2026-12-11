#ifndef VIEWBBC_FORMATTER_H
#define VIEWBBC_FORMATTER_H

#include <stddef.h>

#include "viewbbc/document.h"
#include "viewbbc/markers.h"
#include "viewbbc/ruler.h"

typedef enum {
    VIEWBBC_FORMAT_OK = 0,
    VIEWBBC_FORMAT_MODE_OFF,
    VIEWBBC_FORMAT_NOTHING,
    VIEWBBC_FORMAT_NO_MEMORY
} ViewBBCFormatResult;

/*
 * Format the paragraph/block beginning on start_line to the default ruler.
 * Formatting stops before a blank line or a line beginning with SPACE/TAB.
 * The current BeebView ruler has no left margin, so width is the default
 * ruler width.  When justify is non-zero, all output lines except the last
 * are expanded to the right margin where possible.
 */
ViewBBCFormatResult viewbbc_format_block(ViewBBCDocument *doc,
                                         ViewBBCMarkers *markers,
                                         size_t start_line,
                                         int format_mode,
                                         int justify,
                                         size_t *cursor_line,
                                         size_t *cursor_column);

/* Global VIEW FORMAT command: format the whole document, or the half-open
 * range between two markers. Unlike the immediate FORMAT BLOCK key, command
 * FORMAT does not depend on the current Format Mode toggle. */
ViewBBCFormatResult viewbbc_format_global(ViewBBCDocument *doc,
                                          ViewBBCMarkers *markers,
                                          int has_range,
                                          unsigned first_marker,
                                          unsigned second_marker,
                                          int justify,
                                          size_t *cursor_line,
                                          size_t *cursor_column);

ViewBBCFormatResult viewbbc_format_block_with_ruler(
    ViewBBCDocument *doc, ViewBBCMarkers *markers, size_t start_line, int format_mode,
    int justify, size_t *cursor_line, size_t *cursor_column, const ViewBBCRuler *ruler);
ViewBBCFormatResult viewbbc_format_global_with_ruler(
    ViewBBCDocument *doc, ViewBBCMarkers *markers, int has_range, unsigned first_marker,
    unsigned second_marker, int justify, size_t *cursor_line, size_t *cursor_column,
    const ViewBBCRuler *ruler);

#endif
