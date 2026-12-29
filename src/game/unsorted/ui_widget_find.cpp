/* armcc 5.04 b82 matched TU. */
/* FUN_0013be58 (0x13BE58): searches a UI widget and its children, depth first, for the widget of that name
 * (UiLayout_FindWidget's search from a layout's root). Its own unit, so UiLayout_FindWidget
 * (src/game/unsorted/ui_layout.cpp) does not inline it. It compares childCount (a uint32_t) as signed. Written from the
 * game's code: no zeldaret counterpart, and no assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/class_0063ab30.h"
#include <string.h>

extern "C" {

UiWidget* FUN_0013be58(UiWidget* widget, const char* name) {
    s32 i;
    UiWidget* found;

    if (strcmp(widget->name, name) == 0) {
        return widget;
    }
    for (i = 0; i < (s32)widget->childCount; i++) {
        if (widget->children[i] != NULL) {
            found = FUN_0013be58(widget->children[i], name);
            if (found != NULL) {
                return found;
            }
        }
    }
    return NULL;
}
}
