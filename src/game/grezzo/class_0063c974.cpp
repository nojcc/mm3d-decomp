/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C974. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c974.h"

void Unk63C974::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C974::~Unk63C974() {
}

#ifdef NON_MATCHING
// The code matches, but armcc's symbol is 140 bytes: it keeps the two array addresses after "main" in the
// symbol, while the function table's code column for 0x5FEFE4 is 132 and leaves them out.
void Unk63C974::vfunc_1C(void* arg) {
    s32 i;

    player = UiLayout_FindPlayer(this, "main");
    for (i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, D_00656480[i]);
    }
    for (i = 0; i < 2; i++) {
        texts[i] = ((Unk63C974Pane*)UiLayout_FindWidget(this, D_00656490[i]))->unk_28;
    }
    unk_18C = 0;
    unk_190 = 0;
    unk_194 = 0;
}
#endif
