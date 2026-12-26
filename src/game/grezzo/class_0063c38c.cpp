/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C38C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c38c.h"
#include "grezzo/layout_names.h"

Unk63C38C::Unk63C38C() {
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    player = NULL;
}

Unk63C38C::~Unk63C38C() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C38C::vfunc_1C(void* arg) {
    const char* names[] = { D_00640560, D_00640554, D_0064056C };
    for (s32 i = 0; i < 3; i++) {
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_Play(player, anims[0], 0, 0.0f);
    FUN_0019294c(player);
    unk_180 = 0;
}
