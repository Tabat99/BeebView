#ifndef VIEWBBC_STARTUP_H
#define VIEWBBC_STARTUP_H

#include <stddef.h>

#include "viewbbc/commands.h"
#include "viewbbc/editor.h"

typedef struct {
    int show_help;
    int has_mount;
    int has_file;
    int show_mountlist;
    ViewBBCDFSType mount_type;
    char mount_path[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    char file_path[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
} ViewBBCStartupOptions;

/*
 * Parse command-line startup arguments.
 *
 * Supported syntax:
 *   viewbbc [mount:[ssd:|dsd:]<disc-image>] [file]
 *   viewbbc --mountlist:[ssd:|dsd:]<disc-image>
 *
 * Shell quoting is naturally handled by argv. A matching pair of literal
 * double quotes around either value is also accepted for callers which pass
 * the command line without shell quote removal.
 */
int viewbbc_startup_parse(int argc,
                          char *argv[],
                          ViewBBCStartupOptions *options,
                          char *error,
                          size_t error_size);

/* Apply an optional mount first, then load the optional file. */
int viewbbc_startup_apply(ViewBBCEditor *editor,
                          const ViewBBCStartupOptions *options);

int viewbbc_startup_mountlist(const ViewBBCStartupOptions *options,
                              ViewBBCCommandOutput *output,
                              char *error,
                              size_t error_size);

const char *viewbbc_startup_usage(void);

#endif
