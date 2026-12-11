#ifndef VIEWBBC_CONFIG_H
#define VIEWBBC_CONFIG_H

#include <stddef.h>
#include "viewbbc/editor.h"

#define VIEWBBC_CONFIG_PATH_MAX 1023
#define VIEWBBC_CONFIG_VALUE_MAX 511
#define VIEWBBC_CONFIG_FONT_MAX 63
#define VIEWBBC_CONFIG_BINDING_MAX 63
#define VIEWBBC_CONFIG_KEY_ALIASES 3

#define VIEWBBC_MOD_CTRL  0x01u
#define VIEWBBC_MOD_SHIFT 0x02u
#define VIEWBBC_MOD_ALT   0x04u

typedef enum {
    VIEWBBC_PHYS_NONE = 0,
    VIEWBBC_PHYS_LEFT,
    VIEWBBC_PHYS_RIGHT,
    VIEWBBC_PHYS_UP,
    VIEWBBC_PHYS_DOWN,
    VIEWBBC_PHYS_HOME,
    VIEWBBC_PHYS_END,
    VIEWBBC_PHYS_PAGEUP,
    VIEWBBC_PHYS_PAGEDOWN,
    VIEWBBC_PHYS_INSERT,
    VIEWBBC_PHYS_TAB,
    VIEWBBC_PHYS_BACKSPACE,
    VIEWBBC_PHYS_DELETE,
    VIEWBBC_PHYS_ENTER,
    VIEWBBC_PHYS_ESCAPE,
    VIEWBBC_PHYS_F1,
    VIEWBBC_PHYS_F2,
    VIEWBBC_PHYS_F3,
    VIEWBBC_PHYS_F4,
    VIEWBBC_PHYS_F5,
    VIEWBBC_PHYS_F6,
    VIEWBBC_PHYS_F7,
    VIEWBBC_PHYS_F8,
    VIEWBBC_PHYS_F9,
    VIEWBBC_PHYS_F10,
    VIEWBBC_PHYS_F11,
    VIEWBBC_PHYS_F12,
    VIEWBBC_PHYS_0,
    VIEWBBC_PHYS_1,
    VIEWBBC_PHYS_2,
    VIEWBBC_PHYS_3,
    VIEWBBC_PHYS_4,
    VIEWBBC_PHYS_5,
    VIEWBBC_PHYS_6,
    VIEWBBC_PHYS_7,
    VIEWBBC_PHYS_8,
    VIEWBBC_PHYS_9,
    VIEWBBC_PHYS_SPACE,
    VIEWBBC_PHYS_MINUS,
    VIEWBBC_PHYS_EQUALS,
    VIEWBBC_PHYS_LEFTBRACKET,
    VIEWBBC_PHYS_RIGHTBRACKET,
    VIEWBBC_PHYS_BACKSLASH,
    VIEWBBC_PHYS_SEMICOLON,
    VIEWBBC_PHYS_APOSTROPHE,
    VIEWBBC_PHYS_GRAVE,
    VIEWBBC_PHYS_COMMA,
    VIEWBBC_PHYS_PERIOD,
    VIEWBBC_PHYS_SLASH,
    VIEWBBC_PHYS_A,
    VIEWBBC_PHYS_B,
    VIEWBBC_PHYS_C,
    VIEWBBC_PHYS_D,
    VIEWBBC_PHYS_E,
    VIEWBBC_PHYS_F,
    VIEWBBC_PHYS_G,
    VIEWBBC_PHYS_H,
    VIEWBBC_PHYS_I,
    VIEWBBC_PHYS_J,
    VIEWBBC_PHYS_K,
    VIEWBBC_PHYS_L,
    VIEWBBC_PHYS_M,
    VIEWBBC_PHYS_N,
    VIEWBBC_PHYS_O,
    VIEWBBC_PHYS_P,
    VIEWBBC_PHYS_Q,
    VIEWBBC_PHYS_R,
    VIEWBBC_PHYS_S,
    VIEWBBC_PHYS_T,
    VIEWBBC_PHYS_U,
    VIEWBBC_PHYS_V,
    VIEWBBC_PHYS_W,
    VIEWBBC_PHYS_X,
    VIEWBBC_PHYS_Y,
    VIEWBBC_PHYS_Z
} ViewBBCPhysicalBase;

typedef struct {
    ViewBBCPhysicalBase base;
    unsigned modifiers;
} ViewBBCPhysicalKey;

typedef enum {
    VIEWBBC_MOUSE_NONE = 0,
    VIEWBBC_MOUSE_SELECT,
    VIEWBBC_MOUSE_POSITION,
    VIEWBBC_MOUSE_COPY,
    VIEWBBC_MOUSE_MOVE,
    VIEWBBC_MOUSE_DELETE,
    VIEWBBC_MOUSE_FORMAT
} ViewBBCMouseAction;

typedef struct {
    ViewBBCPhysicalKey key_bindings[VIEWBBC_KEY_QUIT + 1][VIEWBBC_CONFIG_KEY_ALIASES];
    unsigned char key_binding_count[VIEWBBC_KEY_QUIT + 1];
    char key_binding_text[VIEWBBC_KEY_QUIT + 1][VIEWBBC_CONFIG_BINDING_MAX + 1];
    ViewBBCMouseAction mouse_buttons[7]; /* indices 1..6 */
    unsigned mouse_button_modifiers[7]; /* VIEWBBC_MOD_* masks */
    int mouse_wheel_lines;
    size_t buffer_size;
    int line_numbers;
    int rowcols;
    int smoothing;
    int columns_override;
    int rows_override;
    char print_target[VIEWBBC_CONFIG_VALUE_MAX + 1];
    char font[VIEWBBC_CONFIG_FONT_MAX + 1];
    int font_size;
    char path[VIEWBBC_CONFIG_PATH_MAX + 1];
} ViewBBCConfig;

void viewbbc_config_defaults(ViewBBCConfig *config);
int viewbbc_config_default_path(char *out, size_t out_size);
int viewbbc_config_load_file(ViewBBCConfig *config, const char *path);
int viewbbc_config_load_or_create(ViewBBCConfig *config);
int viewbbc_config_write_defaults(const ViewBBCConfig *config, const char *path);
int viewbbc_config_save(const ViewBBCConfig *config);
int viewbbc_config_save_grid(ViewBBCConfig *config, int columns_override, int rows_override);
int viewbbc_config_reset(ViewBBCConfig *config);
int viewbbc_config_parse_physical_key(const char *text, ViewBBCPhysicalKey *key);
ViewBBCKey viewbbc_config_key_for_physical(const ViewBBCConfig *config, ViewBBCPhysicalKey physical);
const char *viewbbc_config_mouse_action_name(ViewBBCMouseAction action);
const char *viewbbc_config_key_setting_name(ViewBBCKey key);
const char *viewbbc_config_key_setting_description(ViewBBCKey key);
int viewbbc_config_set_key_binding(ViewBBCConfig *config, ViewBBCKey key, ViewBBCPhysicalKey physical);
int viewbbc_config_add_key_binding(ViewBBCConfig *config, ViewBBCKey key, ViewBBCPhysicalKey physical);
int viewbbc_config_binding_conflicts(const ViewBBCConfig *config, ViewBBCKey key, ViewBBCPhysicalKey physical);
int viewbbc_config_physical_key_allowed(ViewBBCPhysicalKey physical);
int viewbbc_config_format_physical_key(ViewBBCPhysicalKey physical, char *out, size_t out_size);

#endif
