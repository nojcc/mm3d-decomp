/* armcc 5.04 b82 matched TU. */
/* The UI layouts' lookups (the Grezzo layout classes, docs/grezzo_classes.md). UiLayout_FindAnim finds an animation
 * by name in the layout's resource at +0x04, and UiLayout_FindWidget a widget under the layout's root (+0x08); each
 * one's tail branch to the next function (FUN_00169cfc, FUN_0013be58) is a NOP (armlink's --branchnop). FUN_001598a0
 * finds the layout an entry (+0x154) of that name holds, through the entries' layouts too when asked. Written from the
 * game's code. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/class_0063c138.h"
#include <string.h>

extern "C" {

UiAnim* UiLayout_FindAnim(UiLayout* layout, const char* name) {
    return FUN_00169cfc(layout->layoutClass, name);
}

UiWidget* UiLayout_FindWidget(UiLayout* layout, const char* name) {
    return FUN_0013be58(&layout->root, name);
}

UiLayout* FUN_001598a0(UiLayout* layout, const char* name, s32 recursive) {
    UiWidget** entries = layout->entries;
    s32 i;
    UiLayout* found;

    for (i = 0; i < layout->entryCount; i++) {
        if (FUN_00169e74(entries[i]) == 1) {
            if (strcmp(entries[i]->name, name) == 0) {
                return entries[i]->layout;
            }
            if (recursive && (entries[i]->layout != NULL)) {
                found = FUN_001598a0(entries[i]->layout, name, recursive);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return NULL;
}
}
