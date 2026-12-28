/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr/z_en_pr.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80A324E0's floor test,
 * which MM3D writes floorHeight + 20.0f > world.pos.y.
 * FUN_002e66ec is mm's EnPr_Destroy, the destroy slot of the profile at 0x681730; MM3D also frees the skeleton
 * (FUN_001fd148, 0x2E6710). */
#include "game/actors/En_Pr/z_en_pr.h"

extern "C" {

void FUN_002e66ec(Actor* thisx, PlayState* play) {
    EnPr* self = (EnPr*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

s32 func_80A324E0(EnPr* self, PlayState* play) {
    CollisionPoly* sp54;
    Vec3f sp48;
    s32 bgId;
    WaterBox* waterBox;

    if (BgCheck_EntityLineTest1(&play->colCtx, &self->actor.world.pos, &self->unk_2E0, &sp48, &sp54, 1, 0, 0, 1,
                                &bgId)) {
        return 1;
    }

    if (BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                         &self->unk_2B4, &waterBox)) {
        if ((self->unk_2B4 - 30.0f) < self->actor.world.pos.y) {
            self->unk_2B8 = self->unk_2B4 - 30.0f;
            return 2;
        }
    }

    if ((self->actor.floorHeight + 20.0f) > self->actor.world.pos.y) {
        self->unk_2B8 = self->actor.floorHeight + 20.0f;
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
// func_80A3289C: the game compares the radius with the distance (vcmpe radius, distance; ble) and multiplies unk_2C8
// by the BREG term, where armcc compares the other way round (bcs); reversing the comparison in the C does not change
// armcc's orientation. The z difference's registers differ with it.
void func_80A3289C(EnPr* self, PlayState* play) {
    self->unk_22C = Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos);
    func_80A325E4(self);

    if (sqrtf(SQ(self->actor.world.pos.x - self->actor.home.pos.x) +
              SQ(self->actor.world.pos.z - self->actor.home.pos.z)) < (((BREG(53) * 0.1f) + 0.5f) * self->unk_2C8)) {
        self->unk_206 = 3;
        self->actionFunc = func_80A32A40;
    }
}
#endif
}
