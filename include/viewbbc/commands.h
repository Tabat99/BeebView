#ifndef VIEWBBC_COMMANDS_H
#define VIEWBBC_COMMANDS_H

#include <stddef.h>

#define VIEWBBC_COMMAND_MAX 1023
#define VIEWBBC_COMMAND_ARGUMENT_MAX 1023

typedef enum {
    VIEWBBC_COMMAND_EMPTY = 0,
    VIEWBBC_COMMAND_LOAD,
    VIEWBBC_COMMAND_SAVE,
    VIEWBBC_COMMAND_NEW,
    VIEWBBC_COMMAND_READ,
    VIEWBBC_COMMAND_WRITE,
    VIEWBBC_COMMAND_PRINT,
    VIEWBBC_COMMAND_EXPORT,
    VIEWBBC_COMMAND_COUNT,
    VIEWBBC_COMMAND_SEARCH,
    VIEWBBC_COMMAND_CHANGE,
    VIEWBBC_COMMAND_REPLACE,
    VIEWBBC_COMMAND_FOLD,
    VIEWBBC_COMMAND_FORMAT,
    VIEWBBC_COMMAND_SCREEN,
    VIEWBBC_COMMAND_MODE,
    VIEWBBC_COMMAND_SETUP,
    VIEWBBC_COMMAND_BUFFERSIZE,
    VIEWBBC_COMMAND_LINENUMS,
    VIEWBBC_COMMAND_ROWCOLS,
    VIEWBBC_COMMAND_SMOOTHING,
    VIEWBBC_COMMAND_COLUMNS,
    VIEWBBC_COMMAND_ROWS,
    VIEWBBC_COMMAND_RULER,
    VIEWBBC_COMMAND_VER,
    VIEWBBC_COMMAND_HELP,
    VIEWBBC_COMMAND_CLEAR,
    VIEWBBC_COMMAND_CLS,
    VIEWBBC_COMMAND_CONFIG,
    VIEWBBC_COMMAND_MOUNT,
    VIEWBBC_COMMAND_UNMOUNT,
    VIEWBBC_COMMAND_LIST,
    VIEWBBC_COMMAND_DIR,
    VIEWBBC_COMMAND_SIDE,
    VIEWBBC_COMMAND_LS,
    VIEWBBC_COMMAND_CD,
    VIEWBBC_COMMAND_EXIT,
    VIEWBBC_COMMAND_QUIT,
    VIEWBBC_COMMAND_UNKNOWN,
    VIEWBBC_COMMAND_INVALID
} ViewBBCCommandType;

typedef struct {
    ViewBBCCommandType type;
    char argument[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    int has_argument;
} ViewBBCParsedCommand;

/*
 * Parse a VIEW command line safely.
 *
 * LOAD/SAVE/CD filenames or paths may be unquoted or enclosed by one matching
 * outer pair of double quotes. Inside a matched quoted value, doubled quotes
 * become one literal quote. An unmatched quote is treated literally.
 *
 * Compact CD forms such as CD.., CD~, CD/path and CD\\path are accepted.
 */
int viewbbc_command_parse(const char *line, ViewBBCParsedCommand *out);

/* Canonical command names used by interactive command-line completion. */
size_t viewbbc_command_name_count(void);
const char *viewbbc_command_name_at(size_t index);

/* Apply the same outer-quote/doubled-quote rules to a standalone argument. */
int viewbbc_command_decode_argument(const char *text,
                                    char *out,
                                    size_t out_size,
                                    int *has_argument);

#endif
