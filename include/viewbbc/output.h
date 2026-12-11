#ifndef VIEWBBC_OUTPUT_H
#define VIEWBBC_OUTPUT_H

#include <stddef.h>

#define VIEWBBC_OUTPUT_MAX_LINES 512
#define VIEWBBC_OUTPUT_LINE_MAX 255

typedef struct {
    size_t line_count;
    int truncated;
    size_t highlight_prefix[VIEWBBC_OUTPUT_MAX_LINES];
    char lines[VIEWBBC_OUTPUT_MAX_LINES][VIEWBBC_OUTPUT_LINE_MAX + 1];
} ViewBBCCommandOutput;

void viewbbc_output_clear(ViewBBCCommandOutput *output);
int viewbbc_output_add(ViewBBCCommandOutput *output, const char *text);
int viewbbc_output_addf(ViewBBCCommandOutput *output, const char *format, ...);

#endif
