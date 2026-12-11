#ifndef VIEWBBC_FILESYSTEM_H
#define VIEWBBC_FILESYSTEM_H

#include <stddef.h>

#include "viewbbc/output.h"

#define VIEWBBC_PATH_LIMIT 4096

typedef enum {
    VIEWBBC_LIST_STYLE_VIEW = 0,
    VIEWBBC_LIST_STYLE_DIR,
    VIEWBBC_LIST_STYLE_LS
} ViewBBCListStyle;

typedef struct {
    char *native_cwd;
    char dfs_directory;
    int dfs_drive;
} ViewBBCFilesystemState;

int viewbbc_fs_init(ViewBBCFilesystemState *state);
void viewbbc_fs_destroy(ViewBBCFilesystemState *state);

/* Caller owns *path_out on success. */
int viewbbc_fs_resolve_native(const ViewBBCFilesystemState *state,
                              const char *path,
                              char **path_out);

/* Changes only BeebView's logical native cwd; it never calls chdir(). */
int viewbbc_fs_chdir_native(ViewBBCFilesystemState *state,
                            const char *path,
                            char *error,
                            size_t error_size);

int viewbbc_fs_list_native(const ViewBBCFilesystemState *state,
                           ViewBBCListStyle style,
                           const char *options,
                           ViewBBCCommandOutput *output,
                           char *error,
                           size_t error_size);

/* Complete a native path relative to BeebView's logical cwd.
 * Returns 1 when the directory could be inspected. completion receives the
 * longest common matching path (or the unique path); match_count reports the
 * number of matches and unique_is_directory describes a sole match. When
 * matches is non-NULL, display-ready matching paths are appended to it.
 */
int viewbbc_fs_complete_native(const ViewBBCFilesystemState *state,
                               const char *path_prefix,
                               char *completion,
                               size_t completion_size,
                               size_t *match_count,
                               int *unique_is_directory,
                               ViewBBCCommandOutput *matches);

#endif
