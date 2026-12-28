/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Fu_Mizu/z_bg_fu_mizu.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the actor's home.pos.y and
 * world.pos.y, which BgFuMizu_Update reads through its Actor parameter thisx (the game keeps that argument register
 * for them) where mm writes this->dyna.actor. func_80ADABA4 is static because MM3D inlines it.
 * FUN_003f0c20 (mm's BgFuMizu_Destroy) also frees MM3D's model (0x3F0C3C). */
#include "game/actors/Bg_Fu_Mizu/z_bg_fu_mizu.h"

extern "C" {

static s32 func_80ADABA4(BgFuMizu* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_BG].head;

    while (actor != NULL) {
        if ((actor != NULL) && (actor->id == ACTOR_EN_FU_KAGO) && (actor->colChkInfo.health == 0)) {
            return false;
        }
        actor = actor->next;
    }

    return true;
}

void BgFuMizu_Update(Actor* thisx, PlayState* play) {
    f32 heightTarget;
    BgFuMizu* self = (BgFuMizu*)thisx;

    if (self->unk_160 == 0) {
        if (func_80ADABA4(self, play)) {
            heightTarget = -10.0f + thisx->home.pos.y;
        } else {
            heightTarget = 10.0f + thisx->home.pos.y;
        }
    } else {
        heightTarget = 25.0f + thisx->home.pos.y;
    }
    if (Math_SmoothStepToF(&thisx->world.pos.y, heightTarget, 0.05f, 1.0f, 0.5f) > 1.0f) {
        if (self->unk_160 == 1) {
            Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_WATER_LEVEL_DOWN_FIX);
        } else {
            Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_WATER_LEVEL_DOWN_FIX);
        }
    }
}

void FUN_003f0c20(Actor* thisx, PlayState* play) {
    BgFuMizu* self = (BgFuMizu*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
