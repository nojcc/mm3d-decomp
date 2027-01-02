/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char01/z_dm_char01.c.
 * FUN_00288528 (0x288528) is mm's func_80AA8F2C. MM3D's: play->unk_CDFA is mm's D_80AAAE26, and play->unk_CDFC starts
 * the rise too, from y -300 when it is 1 (0x288548 to 0x288584); unk_2064 is set to 1 (0x28855C); a flag of the save is
 * set when the temple is up (0x2885D4 to 0x2885F4). mm's call of the empty func_80AA8F0C is not there. */
#include "game/actors/Dm_Char01/z_dm_char01.h"

extern "C" {

void FUN_00288528(DmChar01* self, PlayState* play) {
    if (play->unk_CDFA != 0 || play->unk_CDFC != 0) {
        self->unk_2064 = 1;

        if (play->unk_CDFC == 1) {
            self->dyna.actor.world.pos.y = -300.0f;
            self->unk_2060 = 100.0f;
            play->unk_CDFC++;
        }

        Math_SmoothStepToF(&self->dyna.actor.world.pos.y, 0.0f, 0.05f, 6.0f, 0.001f);
        Math_SmoothStepToF(&self->unk_2060, 0.0f, 0.01f, 0.5f, 0.4f);

        if ((s32)self->dyna.actor.world.pos.y >= 0) {
            gCommonData.save.unk_12CE |= 0x80;
            play->unk_CDFA = 2;
            Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_ETCETERA, 5.0f, 202.0f, 294.0f, 0, 0, 0,
                        DEKU_FLOWER_PARAMS(DEKU_FLOWER_TYPE_PINK_WITH_INITIAL_BOUNCE), 1);
            self->actionFunc = FUN_002ad104;
        }
    }
}
}
