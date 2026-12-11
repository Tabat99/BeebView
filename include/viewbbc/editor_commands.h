#ifndef VIEWBBC_EDITOR_COMMANDS_H
#define VIEWBBC_EDITOR_COMMANDS_H

#include "viewbbc/editor.h"

void viewbbc_editor_execute_command(ViewBBCEditor *editor);
void viewbbc_editor_request_drop_file(ViewBBCEditor *editor, const char *path);
void viewbbc_editor_request_exit(ViewBBCEditor *editor);
void viewbbc_editor_handle_confirmation(ViewBBCEditor *editor, int yes);
void viewbbc_editor_continue_output(ViewBBCEditor *editor, int continuous);

#endif
