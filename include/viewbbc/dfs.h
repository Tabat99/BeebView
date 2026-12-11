#ifndef VIEWBBC_DFS_H
#define VIEWBBC_DFS_H

#include <stddef.h>
#include <stdint.h>

#define VIEWBBC_DFS_MAX_FILES_PER_SIDE 31
#define VIEWBBC_DFS_MAX_SIDES 2
#define VIEWBBC_DFS_IMAGE_READ_LIMIT (16u * 1024u * 1024u)

typedef enum {
    VIEWBBC_DFS_TYPE_UNKNOWN = 0,
    VIEWBBC_DFS_TYPE_SSD,
    VIEWBBC_DFS_TYPE_DSD
} ViewBBCDFSType;

typedef struct {
    char name[10]; /* dir '.' + seven-character DFS filename + NUL */
    uint32_t load_address;
    uint32_t exec_address;
    uint32_t length;
    uint16_t start_sector;
    int locked;
    int side;
} ViewBBCDFSFile;

typedef struct {
    char title[13];
    int side;
    size_t file_count;
    ViewBBCDFSFile files[VIEWBBC_DFS_MAX_FILES_PER_SIDE];
} ViewBBCDFSSide;

typedef struct {
    uint8_t *image_data;
    size_t image_size;
    int interleaved;
    int side_count;
    ViewBBCDFSType type;
    ViewBBCDFSSide sides[VIEWBBC_DFS_MAX_SIDES];
} ViewBBCDFSImage;

int viewbbc_dfs_path_is_image(const char *path);
ViewBBCDFSType viewbbc_dfs_type_from_path(const char *path);
const char *viewbbc_dfs_type_name(ViewBBCDFSType type);
int viewbbc_dfs_open(ViewBBCDFSImage *image, const char *path);
int viewbbc_dfs_open_as(ViewBBCDFSImage *image, const char *path, ViewBBCDFSType type);
void viewbbc_dfs_close(ViewBBCDFSImage *image);
const ViewBBCDFSFile *viewbbc_dfs_find_file(const ViewBBCDFSImage *image, const char *name);
int viewbbc_dfs_extract_file(const ViewBBCDFSImage *image,
                             const ViewBBCDFSFile *file,
                             uint8_t **data_out,
                             size_t *length_out);

#endif
