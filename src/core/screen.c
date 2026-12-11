#include "viewbbc/screen.h"

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>

const ViewBBCScreenMode *viewbbc_screen_mode_info(int mode) {
    static const ViewBBCScreenMode modes[] = {
        {80, 32}, {40, 32}, {20, 32}, {80, 25},
        {40, 32}, {20, 32}, {40, 25}, {VIEWBBC_DEFAULT_COLS, VIEWBBC_DEFAULT_ROWS}
    };
    if (mode >= 128 && mode <= 135) mode -= 128;
    if (mode < 0 || mode > 7) return NULL;
    return &modes[mode];
}

int viewbbc_screen_parse_override(const char *text, int minimum, int maximum, int *value) {
    if (toupper((unsigned char)text[0]) == 'M' &&
        toupper((unsigned char)text[1]) == 'O' &&
        toupper((unsigned char)text[2]) == 'D' &&
        toupper((unsigned char)text[3]) == 'E' && text[4] == '\0') {
        *value = 0;
        return 1;
    }
    if (!isdigit((unsigned char)text[0])) return 0;
    char *end;
    const long number = strtol(text, &end, 10);
    if (*end || number < minimum || number > maximum) return 0;
    *value = (int)number;
    return 1;
}

static int checked_cell_count(int cols, int rows, size_t *count_out) {
    if (!count_out || cols <= 0 || rows <= 0) return 0;
    size_t c = (size_t)cols;
    size_t r = (size_t)rows;
    if (c > SIZE_MAX / r) return 0;
    size_t count = c * r;
    if (count > SIZE_MAX / sizeof(ViewBBCCell)) return 0;
    *count_out = count;
    return 1;
}

static size_t index_of(const ViewBBCScreen *screen, int x, int y) {
    return (size_t)y * (size_t)screen->cols + (size_t)x;
}

int viewbbc_screen_init(ViewBBCScreen *screen, int cols, int rows) {
    if (!screen) return 0;
    *screen = (ViewBBCScreen){0};

    size_t cell_count;
    if (!checked_cell_count(cols, rows, &cell_count)) return 0;

    screen->cells = calloc(cell_count, sizeof(ViewBBCCell));
    if (!screen->cells) return 0;

    screen->cols = cols;
    screen->rows = rows;
    screen->cursor_visible = 1;
    viewbbc_screen_clear(screen, ' ', VIEWBBC_ATTR_NONE);
    return 1;
}

int viewbbc_screen_resize(ViewBBCScreen *screen, int cols, int rows) {
    if (!screen || !screen->cells) return 0;
    if (cols == screen->cols && rows == screen->rows) return 1;

    size_t cell_count;
    if (!checked_cell_count(cols, rows, &cell_count)) return 0;
    ViewBBCCell *cells = calloc(cell_count, sizeof(ViewBBCCell));
    if (!cells) return 0;

    free(screen->cells);
    screen->cells = cells;
    screen->cols = cols;
    screen->rows = rows;
    screen->cursor_x = 0;
    screen->cursor_y = 0;
    screen->cursor_visible = 1;
    viewbbc_screen_clear(screen, ' ', VIEWBBC_ATTR_NONE);
    return 1;
}

void viewbbc_screen_destroy(ViewBBCScreen *screen) {
    if (!screen) return;
    free(screen->cells);
    *screen = (ViewBBCScreen){0};
}

void viewbbc_screen_clear(ViewBBCScreen *screen, uint32_t ch, uint8_t attr) {
    if (!screen || !screen->cells || screen->cols <= 0 || screen->rows <= 0) return;
    for (int y = 0; y < screen->rows; ++y) {
        for (int x = 0; x < screen->cols; ++x) {
            ViewBBCCell *cell = &screen->cells[index_of(screen, x, y)];
            cell->ch = ch;
            cell->attr = attr;
        }
    }
}

void viewbbc_screen_put(ViewBBCScreen *screen, int x, int y, uint32_t ch, uint8_t attr) {
    if (!screen || !screen->cells || x < 0 || y < 0 || x >= screen->cols || y >= screen->rows) return;
    ViewBBCCell *cell = &screen->cells[index_of(screen, x, y)];
    cell->ch = ch;
    cell->attr = attr;
}

ViewBBCCell viewbbc_screen_get(const ViewBBCScreen *screen, int x, int y) {
    ViewBBCCell blank = { ' ', VIEWBBC_ATTR_NONE };
    if (!screen || !screen->cells || x < 0 || y < 0 || x >= screen->cols || y >= screen->rows) return blank;
    return screen->cells[index_of(screen, x, y)];
}

void viewbbc_screen_set_cursor(ViewBBCScreen *screen, int x, int y) {
    if (!screen || screen->cols <= 0 || screen->rows <= 0) return;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= screen->cols) x = screen->cols - 1;
    if (y >= screen->rows) y = screen->rows - 1;
    screen->cursor_x = x;
    screen->cursor_y = y;
    screen->cursor_visible = 1;
}

void viewbbc_screen_hide_cursor(ViewBBCScreen *screen) {
    if (!screen) return;
    screen->cursor_visible = 0;
}
