/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Eff_Stk/z_eff_stk.c.
 * func_80BF0DE0. `this` is `self`. MM3D's: the actor is also hidden while the cue's channel is off (0x589C44), with
 * unk146 and unk148 cleared (0x589C80 to 0x589C88), and unk146 stops at 0x4000 (0x589CAC to 0x589CB4). */
#include "game/actors/Eff_Stk/z_eff_stk.h"

extern "C" {

void func_80BF0DE0(EffStk* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_512)) {
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_512)]->id) {
            case 2:
                self->actor.draw = FUN_003c8208;
                if (self->unk146 < 0x3C00) {
                    self->unk146 += 0x400;
                    if (self->unk146 > 0x4000) {
                        self->unk146 = 0x4000;
                    }
                    self->unk148 = Math_SinS(self->unk146) * -630.0f;
                }
                self->unk144++;
                break;

            case 3:
                self->actor.draw = FUN_003c8208;
                if (self->unk146 < 0x3C00) {
                    self->unk146 += 0x400;
                    if (self->unk146 > 0x4000) {
                        self->unk146 = 0x4000;
                    }
                    self->unk148 = Math_SinS(self->unk146) * -630.0f;
                }
                self->unk144--;
                break;

            default:
                self->actor.draw = NULL;
                self->unk146 = 0;
                self->unk148 = 0.0f;
                break;
        }
    } else {
        self->actor.draw = NULL;
        self->unk146 = 0;
        self->unk148 = 0.0f;
    }
}
}
