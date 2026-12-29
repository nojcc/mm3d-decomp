/* armcc 5.04 b82 matched TU. */
/* FUN_00133a34 (0x133A34): sets up the hint movies' list (include/grezzo/class_0063c420.h), its thirteen rows
 * (FUN_00143790) and plays one of its two animations by the mode. The code at 0x11D8BC calls it on its object at
 * +0x148. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c420.h"

extern "C" {

void FUN_00133a34(Unk63C420* self, s32 mode, u8 arg2, Unk63A9F4* arg3) {
    s32 i;

    self->unk_174 = arg3;
    self->unk_179 = 0;
    u8 number = 0;
    if (arg2 != 0) {
        number = arg2 + 1;
    }
    self->unk_438 = number;
    for (i = 0; i < 13; i++) {
        FUN_00143790(self, i);
    }
    if (mode == 0) {
        UiAnimPlayer_Play(self->unk_41C, self->unk_420, 0, 0.0f);
        self->unk_178 = 1;
    } else if (mode == 1) {
        UiAnimPlayer_Play(self->unk_41C, self->unk_42C, 0, 0.0f);
        self->unk_178 = 5;
    }
}
}
