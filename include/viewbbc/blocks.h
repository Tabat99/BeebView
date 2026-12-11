#ifndef VIEWBBC_BLOCKS_H
#define VIEWBBC_BLOCKS_H

#include <stddef.h>

#include "viewbbc/document.h"
#include "viewbbc/markers.h"

typedef enum {
    VIEWBBC_BLOCK_OK = 0,
    VIEWBBC_BLOCK_MARKERS_UNSET,
    VIEWBBC_BLOCK_MARKERS_INVALID,
    VIEWBBC_BLOCK_DESTINATION_INSIDE,
    VIEWBBC_BLOCK_NO_MEMORY
} ViewBBCBlockResult;

ViewBBCBlockResult viewbbc_block_delete(ViewBBCDocument *doc,
                                        ViewBBCMarkers *markers,
                                        size_t *cursor_line,
                                        size_t *cursor_column);

ViewBBCBlockResult viewbbc_block_copy(ViewBBCDocument *doc,
                                      ViewBBCMarkers *markers,
                                      size_t destination_line,
                                      size_t destination_column,
                                      size_t *cursor_line,
                                      size_t *cursor_column);

ViewBBCBlockResult viewbbc_block_move(ViewBBCDocument *doc,
                                      ViewBBCMarkers *markers,
                                      size_t destination_line,
                                      size_t destination_column,
                                      size_t *cursor_line,
                                      size_t *cursor_column);

#endif
