/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom/z_en_bom.c: EnBom_Init, EnBom_Destroy
 * and func_80872648, which is static and inlined. `this` is `self`; calls that take the whole actor take thisx.
 * EnBom_Init, MM3D's:
 * - it clears unk_A54, unk_A50 and unk_A4C and keeps the room's number (0x31C4A4 to 0x31C4BC);
 * - params 2 and 3 become 0, with unk_A50 1 and 2 (0x31C4C0 to 0x31C4DC);
 * - a negative powderKegTimer sets unk_A56, and the keg's own timer is made positive (0x31C544 to 0x31C55C); the keg
 *   then gets the saved rotation back unless unk_140F0 is set (0x31C560 to 0x31C588);
 * - it makes the models, and a keg's skeleton (0x31C5A0, 0x31C5D4, 0x31C600);
 * - a bomb's timer is 105, mm's 70 (0x31C5E4);
 * - func_80872648 also sets unk_18 to 1 (0x31C690), and rotX to 0, mm's 0x4000 (0x31C69C).
 * EnBom_Destroy, NON_MATCHING (see the comment on it), MM3D's:
 * - it saves a keg's place, rotation, scene and negated timer if unk_A56 is set and unk_A54 isn't (0x31C824 to
 *   0x31C884);
 * - it also saves whether the keg was held without PLAYER_STATE3_10000000 (0x31C888 to 0x31C8B4), and reads the player
 *   before it compares the action (0x31C890);
 * - it frees the model, and a keg's skeleton: the keg is tested before either call (0x31C8B8 to 0x31C8F0).
 * CopyF32 and CopyVec3f copy floats where the game copies them through a core register (CONTRIBUTING section 6). */
#include "copy_vec3f.h"
#include "global.h"
#include "game/actors/En_Bom/z_en_bom.h"

static void func_80872648(PlayState* play, Vec3f* arg1) {
    PowderKegFuseSegment* fuseSegmentPtr = &D_00799E18[0];
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_00799E18); i++, fuseSegmentPtr++) {
        Math_Vec3f_Copy(&fuseSegmentPtr->pos, arg1);
        Math_Vec3f_Copy(&fuseSegmentPtr->velocity, &gZeroVec3f);
        fuseSegmentPtr->unk_18 = 1.0f;
        fuseSegmentPtr->rotY = 0;
        fuseSegmentPtr->rotX = 0;
    }
}

extern "C" {

void EnBom_Init(Actor* thisx, PlayState* play) {
    EnBom* self = (EnBom*)thisx;

    Actor_ProcessInitChain(thisx, D_006716F8);
    self->unk_A54 = 0;
    self->unk_A60 = play->roomNum;
    self->unk_A50 = 0;
    self->unk_A4C = 0;
    if (self->actor.params == 2) {
        self->unk_A50 = 1;
        self->actor.params = 0;
    } else if (self->actor.params == 3) {
        self->unk_A50 = 2;
        self->actor.params = 0;
    }

    ActorShape_Init(&self->actor.shape, 700.0f, ActorShadow_DrawCircle, 16.0f);
    self->actor.colChkInfo.mass = 200;
    self->actor.colChkInfo.cylRadius = 5;
    self->actor.colChkInfo.cylHeight = 10;

    self->flashSpeedScale = 7;
    self->isPowderKeg = ENBOM_GET_1(&self->actor);
    if (self->isPowderKeg) {
        play->actorCtx.flags |= ACTORCTX_FLAG_0;
        self->timer = gCommonData.powderKegTimer;
        if (self->timer < 0) {
            self->unk_A56 = 1;
            self->timer = -self->timer;
        }
        if (self->unk_A56 && !gCommonData.unk_140F0) {
            self->actor.shape.rot = gCommonData.unk_140E4;
        }
        FUN_001f4fec(thisx, play, &self->model, 7, NULL);
        FUN_00222064(thisx, play, &self->skelAnime, 9, 2, self->jointTable, self->morphTable, 17);
    } else {
        self->timer = 105;
        FUN_001f4fec(thisx, play, &self->model, 5, NULL);
    }

    Collider_InitCylinder(play, &self->collider1);
    Collider_InitJntSph(play, &self->collider2);
    Collider_SetCylinder(play, &self->collider1, thisx, &D_006716A0);

    if (!self->isPowderKeg) {
        Collider_SetJntSph(play, &self->collider2, thisx, &D_006716D8, self->collider2Elements);
        self->collider1.dim.radius = 6;
        self->collider1.dim.height = 11;
    } else {
        Collider_SetJntSph(play, &self->collider2, thisx, &D_006716E8, self->collider2Elements);
        self->collider1.dim.radius = 20;
        self->collider1.dim.height = 36;
        func_80872648(play, &self->actor.world.pos);
    }

    self->collider2Elements[0].base.atDmgInfo.damage += ENBOM_GET_FF00(thisx);
    self->actor.shape.rot.z &= 0xFF;
    if (ENBOM_GET_80(&self->actor)) {
        self->actor.shape.rot.z |= 0xFF00;
    }

    CopyF32(&self->collider2.elements[0].dim.worldSphere.center.x, &self->actor.world.pos.x);
    CopyF32(&self->collider2.elements[0].dim.worldSphere.center.y, &self->actor.world.pos.y);
    CopyF32(&self->collider2.elements[0].dim.worldSphere.center.z, &self->actor.world.pos.z);

    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;

    if (Actor_HasParent(thisx, play)) {
        self->actionFunc = FUN_002577e0;
        self->actor.room = -1;
        Actor_SetScale(thisx, D_00671698[self->isPowderKeg]);
    } else {
        self->actionFunc = FUN_00587ba4;
        gCommonData.powderKegTimer = 0;
    }
}

#ifdef NON_MATCHING
// 9 words off: the game forms self + 0xA00 before it loads unk_A56 (0x31C814) and loads unk_A54 from it (0x31C830). It
// matches with unk_A54 as a bool, which nothing else in the game shows. Three CopyF32 for the position are further off.
void EnBom_Destroy(Actor* thisx, PlayState* play) {
    EnBom* self = (EnBom*)thisx;

    Collider_DestroyJntSph(play, &self->collider2);
    Collider_DestroyCylinder(play, &self->collider1);
    if (self->isPowderKeg) {
        play->actorCtx.flags &= ~ACTORCTX_FLAG_0;
        if (self->unk_A56 && !self->unk_A54) {
            CopyVec3f(&gCommonData.unk_140D8, &self->actor.world.pos);
            gCommonData.unk_140E4 = self->actor.shape.rot;
            gCommonData.unk_140D4 = play->sceneNum;
            gCommonData.powderKegTimer = -self->timer;

            Player* player = GET_PLAYER(play);

            gCommonData.unk_140F0 =
                (self->actionFunc == FUN_002577e0) && !(player->stateFlags3 & PLAYER_STATE3_10000000);
        }
    }

    // As EnBom_Init makes them: the keg has a skeleton besides its model.
    if (self->isPowderKeg) {
        FUN_004d196c(thisx, &self->model, NULL);
        FUN_001fd148(&self->skelAnime);
    } else {
        FUN_004d196c(thisx, &self->model, NULL);
    }
}
#endif
}
