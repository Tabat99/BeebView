#ifndef VIEWBBC_EDITOR_MOUSE_H
#define VIEWBBC_EDITOR_MOUSE_H

struct ViewBBCEditor;

typedef struct ViewBBCEditor ViewBBCEditor;

void viewbbc_editor_mouse_click(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_shift_click(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_select_word(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_select_line(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_select_all(ViewBBCEditor *editor);
void viewbbc_editor_mouse_drag_begin(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_drag_update(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_drag_autoscroll(ViewBBCEditor *editor, int screen_x, int direction);
void viewbbc_editor_mouse_drag_end(ViewBBCEditor *editor, int screen_x, int screen_y);
void viewbbc_editor_mouse_wheel(ViewBBCEditor *editor, int steps);

#endif
