/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ctower_Gear/z_bg_ctower_gear.c.
 * BgCtowerGear_UpdateOrgan. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * The collision calls are FUN_004d66a0 and FUN_004e9810. */
#include "game/actors/Bg_Ctower_Gear/z_bg_ctower_gear.h"

extern "C" {

#ifdef NON_MATCHING
// 24 off, the game's length. The prologue keeps play in r4 and self in r5; armcc keeps self in r4 and play in r5.
void BgCtowerGear_UpdateOrgan(Actor* thisx, PlayState* play) {
    BgCtowerGear* self = (BgCtowerGear*)thisx;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_104)) {
        switch (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_104)]->id) {
            case 1:
                self->dyna.actor.draw = NULL;
                FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
                break;

            case 2:
                self->dyna.actor.draw = BgCtowerGear_DrawOrgan;
                FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
                break;

            case 3:
                Actor_Kill(&self->dyna.actor);
                break;

            default:
                break;
        }
    }
}
#endif

// 0x4C7334, mm's BgCtowerGear_Draw: the draw slot of the profile (0x65C6D8) of the other actor that uses the clock
// tower's object, a prop as mm's gears are. Draws the model, when there is one, with a copy of the actor's matrix.
void FUN_004c7334(Actor* thisx, PlayState* play) {
    BgCtowerGear* self = (BgCtowerGear*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->dyna.actor.modelMtx);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
