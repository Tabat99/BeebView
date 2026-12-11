#ifndef VIEWBBC_EDITOR_H
#define VIEWBBC_EDITOR_H

#include <stddef.h>
#include <stdint.h>

#include "viewbbc/help.h"
#include "viewbbc/commands.h"
#include "viewbbc/console.h"
#include "viewbbc/dfs.h"
#include "viewbbc/filesystem.h"
#include "viewbbc/markers.h"
#include "viewbbc/output.h"
#include "viewbbc/document.h"
#include "viewbbc/ruler.h"
#include "viewbbc/screen.h"

#define VIEWBBC_STATUS_MAX 159
#define VIEWBBC_COMMAND_HISTORY_MAX 32

typedef enum {
    VIEWBBC_KEY_NONE = 0,
    VIEWBBC_KEY_LEFT,
    VIEWBBC_KEY_RIGHT,
    VIEWBBC_KEY_UP,
    VIEWBBC_KEY_DOWN,
    VIEWBBC_KEY_HOME,
    VIEWBBC_KEY_END,
    VIEWBBC_KEY_PAGE_UP,
    VIEWBBC_KEY_PAGE_DOWN,
    VIEWBBC_KEY_INSERT,
    VIEWBBC_KEY_TAB,
    VIEWBBC_KEY_BACKSPACE,
    VIEWBBC_KEY_DELETE,
    VIEWBBC_KEY_RETURN,
    VIEWBBC_KEY_ESCAPE,
    VIEWBBC_KEY_F0,
    VIEWBBC_KEY_F1,
    VIEWBBC_KEY_F2,
    VIEWBBC_KEY_F3,
    VIEWBBC_KEY_F4,
    VIEWBBC_KEY_F5,
    VIEWBBC_KEY_F6,
    VIEWBBC_KEY_F7,
    VIEWBBC_KEY_F8,
    VIEWBBC_KEY_F9,
    VIEWBBC_KEY_CTRL_F0,
    VIEWBBC_KEY_CTRL_F1,
    VIEWBBC_KEY_CTRL_F2,
    VIEWBBC_KEY_CTRL_F3,
    VIEWBBC_KEY_CTRL_F4,
    VIEWBBC_KEY_CTRL_F5,
    VIEWBBC_KEY_CTRL_F6,
    VIEWBBC_KEY_CTRL_F7,
    VIEWBBC_KEY_CTRL_F8,
    VIEWBBC_KEY_CTRL_F9,
    VIEWBBC_KEY_SHIFT_F0,
    VIEWBBC_KEY_SHIFT_F1,
    VIEWBBC_KEY_SHIFT_F2,
    VIEWBBC_KEY_SHIFT_F3,
    VIEWBBC_KEY_SHIFT_F4,
    VIEWBBC_KEY_SHIFT_F5,
    VIEWBBC_KEY_SHIFT_F6,
    VIEWBBC_KEY_SHIFT_F7,
    VIEWBBC_KEY_SHIFT_F8,
    VIEWBBC_KEY_SHIFT_F9,
    VIEWBBC_KEY_COPY,
    VIEWBBC_KEY_FIND,
    VIEWBBC_KEY_FIND_REPLACE,
    VIEWBBC_KEY_CLIPBOARD_PASTE,
    VIEWBBC_KEY_CLIPBOARD_COPY,
    VIEWBBC_KEY_CLIPBOARD_CUT,
    VIEWBBC_KEY_SELECT_ALL,
    VIEWBBC_KEY_CLS,
    VIEWBBC_KEY_BREAK,
    VIEWBBC_KEY_SHIFT_LEFT,
    VIEWBBC_KEY_SHIFT_RIGHT,
    VIEWBBC_KEY_QUIT
} ViewBBCKey;

typedef enum {
    VIEWBBC_MODE_COMMAND = 0,
    VIEWBBC_MODE_TEXT
} ViewBBCMode;

typedef enum {
    VIEWBBC_MARKER_INPUT_NONE = 0,
    VIEWBBC_MARKER_INPUT_GOTO,
    VIEWBBC_MARKER_INPUT_SET
} ViewBBCMarkerInput;

typedef enum {
    VIEWBBC_CONFIRM_NONE = 0,
    VIEWBBC_CONFIRM_LOAD,
    VIEWBBC_CONFIRM_NEW,
    VIEWBBC_CONFIRM_EXIT,
    VIEWBBC_CONFIRM_CONFIG_RESET,
    VIEWBBC_CONFIRM_DROP_FILE
} ViewBBCConfirmAction;

typedef struct ViewBBCEditor {
    ViewBBCScreen screen;
    ViewBBCDocument document;
    size_t cursor_line;
    size_t cursor_column;
    size_t viewport_top;
    size_t viewport_left;
    int running;
    int insert_mode;
    int format_mode;
    int justify_mode;
    ViewBBCMode mode;
    ViewBBCMarkers markers;
    ViewBBCMarkerInput marker_input;
    int delete_to_char_pending;
    int edit_command_active;
    char edit_command_buffer[3];
    size_t edit_command_length;

    int mouse_dragging;
    int mouse_drag_moved;
    int mouse_selection_active;
    size_t mouse_anchor_line;
    size_t mouse_anchor_column;

    char search_text[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    size_t search_length;
    int search_range_active;
    unsigned search_start_marker;
    unsigned search_end_marker;

    int fold_mode;
    int replace_active;
    char replace_text[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    size_t replace_length;

    char command_buffer[VIEWBBC_COMMAND_MAX + 1];
    size_t command_length;
    size_t command_cursor;
    char command_history[VIEWBBC_COMMAND_HISTORY_MAX][VIEWBBC_COMMAND_MAX + 1];
    size_t command_history_count;
    size_t command_history_index;
    int command_history_browsing;
    char command_history_draft[VIEWBBC_COMMAND_MAX + 1];
    size_t command_history_draft_length;
    int command_completion_pending;
    int command_mouse_dragging;
    int command_selection_active;
    size_t command_selection_anchor;
    size_t command_selection_start;
    size_t command_selection_end;
    int command_view_dragging;
    int command_view_selection_active;
    size_t command_view_selection_anchor;
    size_t command_view_selection_start;
    size_t command_view_selection_end;
    char status_message[VIEWBBC_STATUS_MAX + 1];
    int help_visible;
    ViewBBCHelpTopic help_topic;
    int file_modified;
    int screen_mode;
    size_t ruler_length;
    char *ruler_pattern;
    int columns_override;
    int rows_override;
    int grid_setting_changed;
    int smoothing;
    int smoothing_changed;
    int line_numbers;
    int rowcols;
    size_t output_page_next;
    int output_paging;
    int output_paging_continuous;
    ViewBBCConfirmAction confirm_action;
    ViewBBCMode drop_previous_mode;
    int config_mode_requested;
    int config_reset_requested;
    int buffer_size_changed;
    size_t buffer_size_requested;
    int line_numbers_changed;
    int line_numbers_requested;
    int rowcols_changed;
    int rowcols_requested;
    int print_requested;
    char print_target_override[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    char confirm_argument[VIEWBBC_COMMAND_ARGUMENT_MAX + 1];
    ViewBBCCommandOutput command_output;
    ViewBBCConsole console;
    char config_path[1024];

    char *current_file;
    int current_source_read_only;

    ViewBBCDFSImage mounted_image;
    int image_mounted;
    char *mounted_image_path;
    ViewBBCFilesystemState filesystem;
} ViewBBCEditor;

int viewbbc_editor_init(ViewBBCEditor *editor, int cols, int rows);
void viewbbc_editor_destroy(ViewBBCEditor *editor);
void viewbbc_editor_handle_key(ViewBBCEditor *editor, ViewBBCKey key);
void viewbbc_editor_insert_char(ViewBBCEditor *editor, uint32_t ch);
void viewbbc_editor_render(ViewBBCEditor *editor);
int viewbbc_editor_set_grid(ViewBBCEditor *editor, int mode, int columns_override, int rows_override);
int viewbbc_editor_resize(ViewBBCEditor *editor, int cols, int rows);
ViewBBCRuler viewbbc_editor_ruler(const ViewBBCEditor *editor);
int viewbbc_editor_text_x(const ViewBBCEditor *editor);
void viewbbc_editor_set_line_numbers(ViewBBCEditor *editor, int enabled);
void viewbbc_editor_set_rowcols(ViewBBCEditor *editor, int enabled);

#endif
