/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C568. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c568.h"
#include "grezzo/layout_names.h"

Unk63C568::Unk63C568() {
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    anims[3] = NULL;
    player = NULL;
}

Unk63C568::~Unk63C568() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C568::vfunc_1C(void* arg) {
    const char* names[] = { D_006406C4, D_00640770, D_006406E4, D_00640764 };
    for (s32 i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_Play(player, anims[0], 0, 0.0f);
    FUN_0019294c(player);
}
