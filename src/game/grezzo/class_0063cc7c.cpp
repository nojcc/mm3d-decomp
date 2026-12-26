/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CC7C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cc7c.h"

Unk63CC7C::~Unk63CC7C() {
}

void Unk63CC7C::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);
    unk_180 = NULL;
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_SetAnim(player, UiLayout_FindAnim(this, D_0017EA50));
    UiAnimPlayer_SetFrame(player, (s32)D_0061ED78[0]);
}
