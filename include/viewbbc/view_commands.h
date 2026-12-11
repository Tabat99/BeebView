#ifndef VIEWBBC_VIEW_COMMANDS_H
#define VIEWBBC_VIEW_COMMANDS_H

#include "viewbbc/editor.h"

/* Execute one of the original VIEW-style command-mode operations implemented
 * by this module (READ, WRITE, COUNT, SEARCH, CHANGE, REPLACE, FOLD, SCREEN, MODE). */
int viewbbc_view_command_execute(ViewBBCEditor *editor, const ViewBBCParsedCommand *command);

/* Continue the most recent SEARCH/REPLACE, implementing VIEW NEXT MATCH (CTRL-f1). */
int viewbbc_view_next_match(ViewBBCEditor *editor);

/* Interactive REPLACE responses while text mode shows RP. */
int viewbbc_view_replace_response(ViewBBCEditor *editor, int replace);
void viewbbc_view_cancel_replace(ViewBBCEditor *editor);

#endif
