/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Racedog/z_en_racedog.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnRacedog_UpdateCollision and
 * EnRacedog_GetFloorRot are static: MM3D inlines them.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Racedog/z_en_racedog.h"

extern "C" {

#ifdef NON_MATCHING
// EnRacedog_Update, with EnRacedog_UpdateCollision and EnRacedog_GetFloorRot inlined: 58 words off. The game keeps
// floorRot.x in s16 (from a 0.0f in s17), where armcc zeroes the initializer as an integer and keeps it in r6, and
// copies prevRot from curRot through the address it passed Math_ApproachF (r5). Built with floorRot as a Vec3fCtor it
// is 38 off.
static void EnRacedog_UpdateCollision(EnRacedog* self, PlayState* play) {
    CopyF32(&self->collider.dim.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->collider.dim.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->collider.dim.pos.z, &self->actor.world.pos.z);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 26.0f, 10.0f, 0.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
}

static void EnRacedog_GetFloorRot(EnRacedog* self, Vec3f* floorRot) {
    f32 ny;
    f32 nz;

    if (self->actor.floorPoly != NULL) {
        ny = COLPOLY_GET_NORMAL(self->actor.floorPoly->normal.y);
        nz = COLPOLY_GET_NORMAL(self->actor.floorPoly->normal.z);

        floorRot->x = -Math_Atan2F_XY(1.0f, -nz * ny);
    }
}

void EnRacedog_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnRacedog* self = (EnRacedog*)thisx;
    Vec3f floorRot = { 0.0f, 0.0f, 0.0f };

    self->selectedDogIndex = sSelectedDogInfo.index;

    self->actionFunc(self, play);

    EnRacedog_UpdateCollision(self, play);
    EnRacedog_GetFloorRot(self, &floorRot);
    Math_ApproachF(&self->curRot.x, floorRot.x, 0.2f, 0.1f);

    if (self->prevRot.x > 0.0f) {
        if ((self->curRot.x < 0.0f) && (self->curRot.x > -0.1f)) {
            self->skelAnime.unk_3C.curFrame = 4.0f;
            self->actor.velocity.y = 5.5f;
        }
    }

    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->skelAnime.unk_3C.curFrame = 0.0f;
    }

    CopyF32(&self->prevRot.x, &self->curRot.x);
    CopyF32(&self->prevRot.y, &self->curRot.y);
    CopyF32(&self->prevRot.z, &self->curRot.z);
    SkelAnime_Update(&self->skelAnime);
}
#endif
}
