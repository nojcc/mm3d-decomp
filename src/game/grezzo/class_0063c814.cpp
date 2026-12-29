/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C814. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c814.h"

Unk63C814::Unk63C814() {
    unk_16C = 0;
}

#ifdef NON_MATCHING
// 8 words off: armcc passes the Vec3f in s0-s2 and tail-calls. The game copies it onto the stack
// first. compiler: Vec3f by value.
void Unk63C814::vfunc_08(Vec3f v) {
    Unk63AB30::vfunc_08(v);
}
#endif

void Unk63C814::vfunc_0C() {
    Unk63AB30::vfunc_0C();
    unk_16C = 0;
}

void Unk63C814::vfunc_18() {
}

void Unk63C814::vfunc_20() {
}

void Unk63C814::vfunc_24(void* arg) {
    s32 i;
    UiWidget** list = entries;

    for (i = 0; i < entryCount; i++) {
        UiWidget* entry = list[i];

        if ((entry != NULL) && (entry->layout != NULL)) {
            ((Unk63C814*)entry->layout)->vfunc_24(arg);
        }
    }
}

void Unk63C814::vfunc_1C(void* arg) {
    s32 i;
    UiWidget** list = entries;

    for (i = 0; i < entryCount; i++) {
        if (list[i] != NULL && FUN_00169e74(list[i]) == 1) {
            Unk63C814* child = (Unk63C814*)list[i]->layout;

            if (child != NULL) {
                child->vfunc_1C(arg);
            }
        }
    }
}
