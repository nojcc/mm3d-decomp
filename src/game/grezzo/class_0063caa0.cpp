/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CAA0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. Its vtable isn't emitted here: slot 2 (0x600BEC), its first
 * virtual defined out of line, copies a Vec3f off the stack into 0x5FD538 (compiler: Vec3f on the stack). */
#include "grezzo/class_0063caa0.h"

bool Unk63CAA0::FUN_00600c78(u8 index, const char* name) {
    UiWidget* widget = FUN_006121e8(this, panes[index], name);

    unk_1A0[index] = widget;
    return widget != NULL;
}

UiWidget* Unk63CAA0::FUN_00601010(u8 index) {
    return unk_1B0[index];
}

bool Unk63CAA0::FUN_0060101c(u8 index, const char* name) {
    UiWidget* widget = FUN_006121e8(this, panes[index], name);

    unk_1B0[index] = widget;
    return widget != NULL;
}

// Shows pane index, hides the others.
void Unk63CAA0::vfunc_28(s32 index) {
    s32 i;

    if (enabled) {
        for (i = 0; i < 4; i++) {
            UiWidgetPlace* place = &panes[i]->place; // what both branches show or hide

            if (i == index) {
                UiWidget_Show(place);
            } else {
                UiWidget_Hide(place);
            }
        }
        current = index;
    }
}

UiWidget* Unk63CAA0::FUN_006121dc(u8 index, const char* name) {
    return FUN_006121e8(this, panes[index], name);
}
