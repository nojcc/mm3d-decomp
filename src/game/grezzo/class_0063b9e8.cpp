/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B9E8 (include/grezzo/class_0063b9e8.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. No key function of Unk63B9E8Item is defined here,
 * so this file emits no vtable. */
#include "grezzo/class_0063b9e8.h"

void Unk63B9E8::FUN_005dff04(void* arg) {
    u32 i;

    for (i = 0; i < unk_0CCount; i++) {
        unk_0C[i]->vfunc_0C(arg);
    }
}

void Unk63B9E8::FUN_005dff4c(void* arg) {
    u32 i;

    for (i = 0; i < unk_10Count; i++) {
        if (unk_10[i] != NULL) {
            unk_10[i]->vfunc_14(arg);
        }
    }
}

void Unk63B9E8::FUN_005dff9c(void* arg) {
    u32 i;

    for (i = 0; i < unk_10Count; i++) {
        if (unk_10[i] != NULL) {
            unk_10[i]->vfunc_10(arg);
        }
    }
}
