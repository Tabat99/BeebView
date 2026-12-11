#ifndef VIEWBBC_FILE_IO_H
#define VIEWBBC_FILE_IO_H

#include <stddef.h>
#include <stdint.h>

#include "viewbbc/document.h"

/* Hard guard against accidentally reading arbitrary huge host files. */
#define VIEWBBC_HOST_READ_LIMIT (16u * 1024u * 1024u)

int viewbbc_file_read_all(const char *path,
                          uint8_t **data_out,
                          size_t *length_out,
                          size_t maximum_bytes);
int viewbbc_file_load_document(const char *path, ViewBBCDocument *document);
int viewbbc_file_load_text_document(const char *path, ViewBBCDocument *document);
int viewbbc_file_save_document(const char *path, const ViewBBCDocument *document);
int viewbbc_file_save_range(const char *path, const ViewBBCDocument *document,
                            size_t start_line, size_t start_column,
                            size_t end_line, size_t end_column);
int viewbbc_file_exists(const char *path);

#endif
