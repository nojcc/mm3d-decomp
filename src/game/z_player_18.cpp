/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * func_808577E0 (0x227D18). `this` is `self`. MM3D adds two thirds of mm's 0.08 and -0.07 to unk_B48, for 30 frames a
 * second (0x227D54, 0x227D58), and calls FUN_0023cbac, which takes two thirds of its step, for mm's Math_StepUntilF
 * (0x227DA4). */
#include "global.h"
#include "z3Dplayer.h"

extern "C" {

void func_808577E0(Player* self) {
    f32 temp_fa1 = ABS_ALT(self->av2.actionVar2) * 0.00004f;

    if (self->unk_ABC < temp_fa1) {
        self->unk_B48 += 0.08f * 2.0f / 3.0f;
    } else {
        self->unk_B48 += -0.07f * 2.0f / 3.0f;
    }

    self->unk_B48 = CLAMP(self->unk_B48, -0.2f, 0.14f);
    if (fabsf(self->unk_B48) < 0.12f) {
        if (FUN_0023cbac(&self->unk_ABC, temp_fa1, self->unk_B48)) {
            self->unk_B48 = 0.0f;
        }
    } else {
        self->unk_ABC += self->unk_B48;
        self->unk_ABC = CLAMP(self->unk_ABC, -0.7f, 0.3f);
    }
}
}
