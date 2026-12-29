/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Famos/z_en_famos.c.
 * EnFamos_Chase, with EnFamos_UpdateBobbingHeight inlined. */
#include "game/actors/En_Famos/z_en_famos.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D no longer pitches toward the player. About 15 words off.
static void EnFamos_UpdateBobbingHeight(EnFamos* self) {
    if (self->hoverTimer == 0) {
        self->hoverTimer = 45;
    }

    self->hoverTimer--;
    self->actor.world.pos.y = (Math_SinS(self->hoverTimer * (0x10000 / 30.0f)) * 10.0f) + 100.0f + self->baseHeight;

    if (ABS_ALT(self->flipRot) > 0x4000) {
        Actor_PlaySfx_Flagged(&self->actor, 0x10006FD);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, 0x10006FC);
    }
}

void EnFamos_Chase(EnFamos* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 surfaceType;

    EnFamos_UpdateBobbingHeight(self);
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x800);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    surfaceType = FUN_004de2c0(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId);
    if ((self->actor.xzDistToPlayer < 180.0f) && (self->actor.floorHeight > BGCHECK_Y_MIN) &&
        ((surfaceType != 12) && (surfaceType != 13))) {
        FUN_0048ff38(self);
    } else if ((Player_GetMask(play) == PLAYER_MASK_STONE) ||
               (self->aggroDistance + 240.0f < FUN_00503b04(&player->actor, &self->actor.world.pos)) ||
               !Actor_IsFacingPlayer(&self->actor, 0x6000)) {
        self->stateTimer = 90;
        self->actor.world.rot.x = -0x4000;
        if (self->animatedMaterialIndex == FAMOS_ANIMATED_MAT_NORMAL) {
            self->unk_4E4->Pause();
            self->unk_4E4->vfunc_3C(0.0f);
        }
        self->actionFunc = FUN_0055d4f8;
        self->actor.speed = 0.0f;
    }
}
#endif
}
