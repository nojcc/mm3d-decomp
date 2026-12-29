/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D17EC, with func_808D14DC, func_808D2700, func_808D0908 and func_808D08D0 inlined. `this` is `self`. MM3D's:
 * the end frame is read and stored through the skeleton's accessors (0x24C14C, 0x24C174); func_808D14DC copies the
 * position a member at a time with CopyF32, x, z, then y (0x24C04C to 0x24C060); func_808D0C14 is FUN_00443f30
 * (0x24C19C); the timers are 75 and 2250 (mm 50 and 1500), 20 to 30 frames a second (0x24C1A0, 0x24C1E4); the
 * animations are indices, 2 for gWallmasterJumpAnim, whose last frame is FUN_00240c0c (0x24C164), and 10 for
 * gWallmasterIdleAnim, through FUN_0050f550 (0x24C1D8); and the skeleton update is FUN_004cfab0.
 * func_808D08D0 sets unk_190 to 60 (mm 40; 0x24C208). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

static void func_808D14DC(EnFloormas* self, PlayState* play) {
    Vec3f sp34;
    Vec3f sp28;

    CopyF32(&sp34.x, &self->actor.world.pos.x);
    CopyF32(&sp34.z, &self->actor.world.pos.z);
    CopyF32(&sp34.y, &self->actor.floorHeight);

    sp28.y = 2.0f;
    sp28.x = Math_SinS(self->actor.shape.rot.y + 0x6000) * 7.0f;
    sp28.z = Math_CosS(self->actor.shape.rot.y + 0x6000) * 7.0f;

    func_800B1210(play, &sp34, &sp28, &gZeroVec3f, 0x1C2, 0x64);
    sp28.x = Math_SinS(self->actor.shape.rot.y - 0x6000) * 7.0f;
    sp28.z = Math_CosS(self->actor.shape.rot.y - 0x6000) * 7.0f;
    func_800B1210(play, &sp34, &sp28, &gZeroVec3f, 0x1C2, 0x64);
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_FLOORMASTER_SLIDING);
}

static void func_808D2700(EnFloormas* self) {
    FUN_0050f550(&self->skelAnime, FLOORMAS_ANIM_IDLE);
    self->unk_18E = 0;
    self->unk_194 = 1500 * 3 / 2;
    self->actor.params = ENFLOORMAS_GET_7FFF_40;
    self->actor.speed = 0.0f;
    func_808D08D0(self);
    self->actionFunc = func_808D2764;
}

void func_808D17EC(EnFloormas* self, PlayState* play) {
    s32 sp24 = self->actor.bgCheckFlags & BGCHECKFLAG_GROUND;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        if (self->actor.params != ENFLOORMAS_GET_7FFF_40) {
            func_808D0908(self);
        }

        if (self->actor.velocity.y < -4.0f) {
            if (self->actor.scale.x > 0.009f) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_FALL_LAND);
            } else {
                Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_SM_LAND);
            }
        }
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->actor.speed = 0.0f;
    }

    if (sp24 != 0) {
        Math_StepToF(&self->actor.speed, 0.0f, 2.0f);
    }

    if ((self->actor.speed > 0.0f) && ((self->actor.world.pos.y - self->actor.floorHeight) < 12.0f)) {
        func_808D14DC(self, play);
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->unk_18E != 0) {
            self->unk_18E--;
        }

        if ((self->unk_18E == 0) && (sp24 != 0)) {
            if (SkelAnime_GetEndFrame(&self->skelAnime) < 45.0f) {
                SkelAnime_SetEndFrame(&self->skelAnime, FUN_00240c0c(&self->skelAnime, FLOORMAS_ANIM_JUMP));
            } else if (self->actor.params == ENFLOORMAS_GET_7FFF_40) {
                func_808D2700(self);
            } else {
                FUN_00443f30(self);
                self->unk_194 = 50 * 3 / 2;
            }
        }
    }

    Math_ScaledStepToS(&self->actor.shape.rot.x, 0, 0x140);
    Math_StepToS(&self->unk_192, -1600, 100);
}
}
