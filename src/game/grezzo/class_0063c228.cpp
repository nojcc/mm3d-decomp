/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C228. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c228.h"

void Unk63C228::vfunc_1C() {
    s32 i;

    FUN_005fd750(this);
    for (i = 0; i < 3; i++) {
        players[i] = UiLayout_FindPlayer(this, D_00656564[i]);
    }
    for (i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, D_00656570[i]);
    }
    UiAnimPlayer_Play(players[1], anims[0], 1, 0.0f);
    UiAnimPlayer_Play(players[2], anims[3], 0, 0.0f);
    UiAnimPlayer_SetFrame(players[2], 0.0f);
    FUN_00161958((char*)players[2]);
}
