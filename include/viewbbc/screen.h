#ifndef VIEWBBC_SCREEN_H
#define VIEWBBC_SCREEN_H

#include <stddef.h>
#include <stdint.h>

#define VIEWBBC_DEFAULT_SCREEN_MODE 7
#define VIEWBBC_DEFAULT_COLS 40
#define VIEWBBC_DEFAULT_ROWS 25
#define VIEWBBC_MIN_COLUMN_OVERRIDE 40
#define VIEWBBC_MAX_COLUMN_OVERRIDE 160
#define VIEWBBC_MIN_ROW_OVERRIDE 25
#define VIEWBBC_MAX_ROW_OVERRIDE 50

typedef enum {
    VIEWBBC_ATTR_NONE    = 0,
    VIEWBBC_ATTR_REVERSE = 1u << 0,
    VIEWBBC_ATTR_BOLD    = 1u << 1
} ViewBBCAttributes;

typedef struct {
    uint32_t ch;
    uint8_t attr;
} ViewBBCCell;

typedef struct {
    int cols;
    int rows;
    int cursor_x;
    int cursor_y;
    int cursor_visible;
    ViewBBCCell *cells;
} ViewBBCScreen;

typedef struct {
    int cols;
    int rows;
} ViewBBCScreenMode;

const ViewBBCScreenMode *viewbbc_screen_mode_info(int mode);
/* A zero override follows the active BBC mode. */
int viewbbc_screen_parse_override(const char *text, int minimum, int maximum, int *value);
int viewbbc_screen_init(ViewBBCScreen *screen, int cols, int rows);
int viewbbc_screen_resize(ViewBBCScreen *screen, int cols, int rows);
void viewbbc_screen_destroy(ViewBBCScreen *screen);
void viewbbc_screen_clear(ViewBBCScreen *screen, uint32_t ch, uint8_t attr);
void viewbbc_screen_put(ViewBBCScreen *screen, int x, int y, uint32_t ch, uint8_t attr);
ViewBBCCell viewbbc_screen_get(const ViewBBCScreen *screen, int x, int y);
void viewbbc_screen_set_cursor(ViewBBCScreen *screen, int x, int y);
void viewbbc_screen_hide_cursor(ViewBBCScreen *screen);

#endif
