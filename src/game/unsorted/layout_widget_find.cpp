/* armcc 5.04 b82 matched TU. */
/* FUN_0060adf0 (0x60ADF0): FUN_0013be58's search of a widget and its children for a name, with one level more written
 * out. FUN_0060ade8 (src/game/unsorted/layout_widget_find_from_root.cpp) goes on into it. Written from the game's code:
 * no zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063ab30.h"
#include <string.h>

static inline UiWidget* Search(UiWidget* widget, const char* name) {
    s32 i;
    UiWidget* found;

    if (strcmp(widget->name, name) == 0) {
        return widget;
    }
    for (i = 0; i < (s32)widget->childCount; i++) {
        if (widget->children[i] != NULL) {
            found = (UiWidget*)FUN_0013be58(widget->children[i], name);
            if (found != NULL) {
                return found;
            }
        }
    }
    return NULL;
}

extern "C" {

void* FUN_0060adf0(UiWidget* widget, const char* name) {
    s32 i;

    if (strcmp(widget->name, name) == 0) {
        return widget;
    }
    for (i = 0; i < (s32)widget->childCount; i++) {
        if (widget->children[i] != NULL) {
            void* found = Search(widget->children[i], name);
            if (found != NULL) {
                return found;
            }
        }
    }
    return NULL;
}
}
