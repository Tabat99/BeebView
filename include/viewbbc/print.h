#ifndef VIEWBBC_PRINT_H
#define VIEWBBC_PRINT_H

#include <stddef.h>
#include "viewbbc/document.h"

#define VIEWBBC_PRINTER_NAME_MAX 127
#define VIEWBBC_PRINTER_LIST_MAX 64

typedef struct {
    char name[VIEWBBC_PRINTER_NAME_MAX + 1];
    int is_default;
    int accepting;
    char status[160];
} ViewBBCPrinterInfo;

/*
 * Send/export a document.
 *
 * Supported targets:
 *   file:/path/name       - backward-compatible alias for text:
 *   text:/path/name.txt   - plain text with LF line endings
 *   pdf:/path/name.pdf    - portable PDF using a built-in Courier font
 *   odt:/path/name.odt    - OpenDocument Text
 *   printer:default       - system default queue (Unix-like systems)
 *   printer:QUEUE         - named queue
 */
int viewbbc_print_document(const ViewBBCDocument *document,
                           const char *target,
                           char *message,
                           size_t message_size);

/* Discover printers through the host spooler. On Unix this uses lpstat.
   Failure is reported in message; zero printers is a successful query. */
int viewbbc_printer_list(ViewBBCPrinterInfo *printers,
                         size_t capacity,
                         size_t *count,
                         char *message,
                         size_t message_size);

#endif
