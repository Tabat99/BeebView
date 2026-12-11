#ifndef VIEWBBC_MARKERS_H
#define VIEWBBC_MARKERS_H

#include <stddef.h>

#define VIEWBBC_MARKER_COUNT 6u

typedef struct {
    size_t line;
    size_t column;
    int set;
} ViewBBCMarker;

typedef struct {
    ViewBBCMarker marker[VIEWBBC_MARKER_COUNT];
} ViewBBCMarkers;

void viewbbc_markers_clear(ViewBBCMarkers *markers);
int viewbbc_markers_set(ViewBBCMarkers *markers, unsigned number, size_t line, size_t column);
int viewbbc_markers_unset(ViewBBCMarkers *markers, unsigned number);
int viewbbc_markers_get(const ViewBBCMarkers *markers, unsigned number, size_t *line, size_t *column);

#endif
