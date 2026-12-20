/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CB94 (include/grezzo/class_0063cb94.h): slots 1, 2, 3 (NON_MATCHING), 17 to 20 and 26.
 * Slot 0 is not defined here, so this file does not emit the vtable. No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063cb94.h"

void Unk63CB94::vfunc_04() {
    if (unk_11) {
        unk_10 = 1;
    }
}

void Unk63CB94::vfunc_08() {
    if (unk_11) {
        unk_10 = 1;
    }
}

#ifdef NON_MATCHING
// The game sets the step with movne #16 before moveq #32; armcc puts moveq #32 first however the test is written.
void Unk63CB94::vfunc_0C(s32 arg) {
    unk_0C += unk_08 + ((arg == 54) ? 32 : 16);
}
#endif

void Unk63CB94::vfunc_44() {
    unk_0C += unk_08 + 48;
}

void Unk63CB94::vfunc_48() {
    unk_0C += unk_08 + 32;
}

void Unk63CB94::vfunc_4C() {
    unk_0C += unk_08 + 80;
}

void Unk63CB94::vfunc_50() {
    unk_0C += unk_08 + 48;
}

void Unk63CB94::vfunc_68() {
    if (!unk_11) {
        unk_10 = 1;
    }
}
