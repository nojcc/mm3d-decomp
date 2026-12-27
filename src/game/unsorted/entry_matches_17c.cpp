/* FUN_001c4b6c (0x1C4B6C): whether the Telop layout's player holds the animation timeTelop_display, or holds
 * timeTelop_vanish and is still playing. 0x1B6C40 and EnJso_TellHint call it on MessageMgr's layout at +0x30, which
 * FUN_00135790 makes from "Joker.Main.Telop" (0x135810).
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063c974.h"

extern "C" bool FUN_001c4b6c(UiLayout* layout) {
    Unk63C974* self = (Unk63C974*)layout;
    UiAnimPlayer* player = (UiAnimPlayer*)self->player;

    return (player->anim == self->anims[2]) || ((player->anim == self->anims[3]) && player->playing);
}
