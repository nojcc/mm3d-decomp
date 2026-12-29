/* armcc 5.04 b82 matched TU. */
/* FUN_00159864 (0x159864): finds count widgets of a layout by name with UiLayout_FindWidget. Its own unit, so
 * UiLayout_FindWidget (src/game/unsorted/ui_layout.cpp) stays a call. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/class_0063c814.h"

extern "C" {

void FUN_00159864(UiLayout* layout, const char** names, UiWidget** widgets, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        widgets[i] = UiLayout_FindWidget(layout, names[i]);
    }
}
}
