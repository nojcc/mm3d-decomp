/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C228. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c228.h"

Unk63C228::Unk63C228() {
    players[0] = NULL;
    players[1] = NULL;
    players[2] = NULL;
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    anims[3] = NULL;
}

Unk63C228::~Unk63C228() {
}

void Unk63C228::vfunc_1C(void* arg) {
    s32 i;

    Unk63C814::vfunc_1C(arg);
    for (i = 0; i < 3; i++) {
        players[i] = (UiAnimPlayer*)UiLayout_FindPlayer(this, D_00656564[i]);
    }
    for (i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, D_00656570[i]);
    }
    UiAnimPlayer_Play(players[1], anims[0], 1, 0.0f);
    UiAnimPlayer_Play(players[2], anims[3], 0, 0.0f);
    UiAnimPlayer_SetFrame(players[2], 0.0f);
    FUN_00161958(players[2]);
}

void Unk63C228::vfunc_20() {
    players[0] = NULL;
    players[1] = NULL;
    players[2] = NULL;
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    anims[3] = NULL;
}

extern "C" {

// 0x5F3428: stops players[2] on the state's frame of anims[3]; state 5 resets it instead.
void FUN_005f3428(Unk63C228* self, u8 state) {
    if (state != 5) {
        UiAnimPlayer_Play(self->players[2], self->anims[3], 0, 0.0f);
        UiAnimPlayer_SetFrame(self->players[2], state);
        FUN_00161958(self->players[2]);
    } else {
        FUN_00179e40(self->players[2]);
    }
}
}
