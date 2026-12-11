#ifndef VIEWBBC_DOCUMENT_H
#define VIEWBBC_DOCUMENT_H

#include <stddef.h>
#include <stdint.h>

#define VIEWBBC_MIN_WORKSPACE_LIMIT (32u * 1024u)
#define VIEWBBC_DEFAULT_WORKSPACE_LIMIT (1024u * 1024u)
#define VIEWBBC_MAX_WORKSPACE_LIMIT (100u * 1024u * 1024u)

typedef struct {
    uint8_t *data;
    size_t length;
    size_t capacity;
    char command[3]; /* optional two-letter VIEW stored/edit command */
} ViewBBCLine;

typedef struct {
    ViewBBCLine *lines;
    size_t line_count;
    size_t line_capacity;
    size_t workspace_limit;
    size_t used_bytes;
} ViewBBCDocument;

int viewbbc_document_init(ViewBBCDocument *doc);
int viewbbc_document_init_with_limit(ViewBBCDocument *doc, size_t workspace_limit);
void viewbbc_document_destroy(ViewBBCDocument *doc);
void viewbbc_document_clear(ViewBBCDocument *doc);

size_t viewbbc_document_line_count(const ViewBBCDocument *doc);
size_t viewbbc_document_line_length(const ViewBBCDocument *doc, size_t line);
uint8_t viewbbc_document_char_at(const ViewBBCDocument *doc, size_t line, size_t column);
const char *viewbbc_document_command_at(const ViewBBCDocument *doc, size_t line);
int viewbbc_document_set_command(ViewBBCDocument *doc, size_t line, const char command[2]);
int viewbbc_document_delete_command(ViewBBCDocument *doc, size_t line);
size_t viewbbc_document_bytes_used(const ViewBBCDocument *doc);
size_t viewbbc_document_bytes_free(const ViewBBCDocument *doc);
size_t viewbbc_document_workspace_limit(const ViewBBCDocument *doc);
int viewbbc_document_set_workspace_limit(ViewBBCDocument *doc, size_t workspace_limit);
int viewbbc_workspace_parse_size(const char *text, size_t *bytes_out);
void viewbbc_workspace_format_size(size_t bytes, char *out, size_t out_size);

int viewbbc_document_insert_char(ViewBBCDocument *doc, size_t line, size_t column, uint8_t ch);
int viewbbc_document_overwrite_char(ViewBBCDocument *doc, size_t line, size_t column, uint8_t ch);
int viewbbc_document_pad_line_to(ViewBBCDocument *doc, size_t line, size_t length);
int viewbbc_document_delete_char(ViewBBCDocument *doc, size_t line, size_t column);
int viewbbc_document_blank_char(ViewBBCDocument *doc, size_t line, size_t column);
int viewbbc_document_delete_to_end(ViewBBCDocument *doc, size_t line, size_t column);
int viewbbc_document_delete_to_char(ViewBBCDocument *doc, size_t line, size_t column, uint8_t target, size_t *removed_out);
int viewbbc_document_split_line(ViewBBCDocument *doc, size_t line, size_t column);
int viewbbc_document_join_with_previous(ViewBBCDocument *doc, size_t line);
int viewbbc_document_join_with_next(ViewBBCDocument *doc, size_t line);
int viewbbc_document_insert_line(ViewBBCDocument *doc, size_t line);
int viewbbc_document_delete_line(ViewBBCDocument *doc, size_t line);

/* Parse a byte-oriented VIEW-style file. CR, LF and CRLF are accepted. */
int viewbbc_document_load_bytes(ViewBBCDocument *doc, const uint8_t *data, size_t length);

/* Safe command-mode text operations. */
size_t viewbbc_document_count_words(const ViewBBCDocument *doc);
int viewbbc_document_find(const ViewBBCDocument *doc,
                          const uint8_t *needle, size_t needle_length,
                          size_t start_line, size_t start_column,
                          size_t *line_out, size_t *column_out);
int viewbbc_document_insert_bytes_at(ViewBBCDocument *doc,
                                     size_t line, size_t column,
                                     const uint8_t *data, size_t length);
int viewbbc_document_replace_at(ViewBBCDocument *doc,
                                size_t line, size_t column, size_t old_length,
                                const uint8_t *replacement, size_t replacement_length);
int viewbbc_document_replace_all(ViewBBCDocument *doc,
                                 const uint8_t *needle, size_t needle_length,
                                 const uint8_t *replacement, size_t replacement_length,
                                 size_t *replacement_count);

#endif
