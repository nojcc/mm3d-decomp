/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nimotsu/z_en_nimotsu.c.
 * EnNimotsu_Update. `this` is `self`. The frame counter is PlayState.frames (mm's play->state.frames).
 * UpdateCollision is static: MM3D inlines it, and its oc set is FUN_002130a4 (mm's CollisionCheck_SetOC).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnNimotsu_Init. Gravity is stored before the timer, which starts at 15, mm's 10. It builds the model with
 * FUN_001f4fec and sets bit 3 of actor.unk_020.
 * FUN_003fec94 (mm's EnNimotsu_Destroy) also frees MM3D's model (0x3FECAC). */
#include "game/actors/En_Nimotsu/z_en_nimotsu.h"

extern "C" {

static void EnNimotsu_UpdateCollision(EnNimotsu* self, PlayState* play) {
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 32.0f, 30.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
}

void EnNimotsu_Update(Actor* thisx, PlayState* play) {
    EnNimotsu* self = (EnNimotsu*)thisx;
    Vec3f dustPosition;

    Actor_MoveWithGravity(&self->actor);

    if (!(self->dustDone & 1) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (DECR(self->timer) == 0) {
            self->dustDone |= 1;
        }

        if ((play->frames % 3) == 0) {
            dustPosition.x = self->actor.world.pos.x + Rand_CenteredFloat(15.0f);
            CopyF32(&dustPosition.y, &self->actor.world.pos.y);
            dustPosition.z = self->actor.world.pos.z + Rand_CenteredFloat(15.0f);
            Actor_SpawnFloorDustRing(play, &self->actor, &dustPosition, 20.0f, 0, 2.0f, 0, 0, false);
        }
    }

    EnNimotsu_UpdateCollision(self, play);
}

// mm's sCylinderInit.
extern ColliderCylinderInit sNimotsuCylinderInit; // 0x0067F4CC

void EnNimotsu_Init(Actor* thisx, PlayState* play) {
    EnNimotsu* self = (EnNimotsu*)thisx;

    Collider_InitCylinder(play, &self->collider);
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sNimotsuCylinderInit);
    self->actor.gravity = -0.5f;
    self->timer = 15;
    Actor_SetScale(&self->actor, 0.01f);
    FUN_001f4fec(&self->actor, play, &self->model, 1, NULL);
    self->actor.unk_020[0] |= 8;
}

void FUN_003fec94(Actor* thisx, PlayState* play) {
    EnNimotsu* self = (EnNimotsu*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
