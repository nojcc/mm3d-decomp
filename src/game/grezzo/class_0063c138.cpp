/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C138. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c138.h"

void Unk63C138::vfunc_1C(void* arg) {
    UiAnimPlayer* player;
    UiAnim* anim;

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, D_006B0AF0);
    anim = FUN_00169cfc(layoutClass, D_006B0AF5);
    UiAnimPlayer_Play(player, anim, 1, 0.0f);
}
