/* armcc 5.04 b82 matched TU. */
/* FUN_006121e8 (0x6121E8): searches a widget and what is under it, last child first, for one with an element and the
 * given name. Without a name it takes the first whose element isn't a text. Kinds 1 and 2 (FUN_00169e74) are passed
 * over by cases of their own (0x612208). Written from the game's code. */
#include "grezzo/class_0063ab30.h"
#include "grezzo/class_0063caa0.h"
#include <string.h>

extern "C" {

UiWidget* FUN_006121e8(void* self, UiWidget* widget, const char* name) {
    s32 i;
    UiWidget* found;

    switch (FUN_00169e74(widget)) {
        case 0:
            for (i = widget->childCount - 1; i >= 0; i--) {
                if (widget->children[i] != NULL) {
                    found = FUN_006121e8(self, widget->children[i], name);
                    if (found != NULL) {
                        return found;
                    }
                }
            }
            break;

        case 3:
            if (widget->element != NULL) {
                if (((name == NULL) && (widget->element->type != 3)) || (strcmp(widget->name, name) == 0)) {
                    return widget;
                }
            }
            break;

        case 1:
        case 2:
            break;
    }
    return NULL;
}
}
