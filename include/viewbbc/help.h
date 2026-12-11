#ifndef VIEWBBC_HELP_H
#define VIEWBBC_HELP_H

#include <stddef.h>

typedef enum {
    VIEWBBC_HELP_FILE_SYSTEM = 0,
    VIEWBBC_HELP_EDITING,
    VIEWBBC_HELP_CONFIGURATION
} ViewBBCHelpGroup;

typedef enum {
    VIEWBBC_HELP_TOPIC_ALL = 0,
    VIEWBBC_HELP_TOPIC_EDIT,
    VIEWBBC_HELP_TOPIC_FILES,
    VIEWBBC_HELP_TOPIC_KEYS,
    VIEWBBC_HELP_TOPIC_CONF
} ViewBBCHelpTopic;

typedef struct {
    ViewBBCHelpGroup group;
    const char *syntax;
    const char *description;
} ViewBBCHelpEntry;

const ViewBBCHelpEntry *viewbbc_help_entries(size_t *count_out);
const char *viewbbc_help_group_name(ViewBBCHelpGroup group);
int viewbbc_help_topic_parse(const char *subject, ViewBBCHelpTopic *topic_out);

#endif
