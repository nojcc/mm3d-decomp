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

void* UiLayout_FindAnim(void* layout, const char* name) {
    return FUN_00169cfc(((Unk63AB30*)layout)->unk_04, name);
}

void* UiLayout_FindWidget(void* layout, const char* name) {
    return FUN_0013be58(&((Unk63AB30*)layout)->root, name);
}

void* FUN_001598a0(void* layout, const char* name, s32 recursive) {
    Unk63AB30Entry** entries = ((Unk63AB30*)layout)->entries;
    s32 i;
    void* found;

    for (i = 0; i < ((Unk63AB30*)layout)->entryCount; i++) {
        if (FUN_00169e74(entries[i]) == 1) {
            if (strcmp(entries[i]->name, name) == 0) {
                return entries[i]->child;
            }
            if (recursive && (entries[i]->child != NULL)) {
                found = FUN_001598a0(entries[i]->child, name, recursive);
                if (found != NULL) {
                    return found;
                }
            }
        }
    }
    return NULL;
}
}
