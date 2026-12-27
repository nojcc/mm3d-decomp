/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D2764, with func_808D0908 and func_808D1ED4 inlined, as mm's but for `this`, which is `self`.
 * MM3D's: func_800B3030 takes one more argument, 11 (0x37CF2C); params is stored after the hookshot flags (0x37D0E8),
 * where mm stores it before them. The collider's radius and height are floats, and the game cuts them to 16 bits first
 * (0x37D048, 0x37D070), as mm's s16 fields do. The animations are indices. SkelAnime_Update is FUN_004cfab0,
 * Animation_PlayOnce FUN_0050f550 and func_808D0C14 FUN_00443f30. CopyF32 copies a float where the game copies it
 * through a core register (0x37CEEC, 0x37CF18). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

static void func_808D0908(EnFloormas* self) {
    self->collider.base.colMaterial = COL_MATERIAL_HIT0;
    self->collider.base.acFlags &= ~AC_HARD;
    self->collider.elem.acDmgInfo.dmgFlags |= 0x8000;
    self->unk_190 = 0;
}

static void func_808D1ED4(EnFloormas* self, PlayState* play) {
    Vec3f sp34;

    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;
    CopyF32(&sp34.x, &self->actor.world.pos.x);
    sp34.y = self->actor.world.pos.y + 15.0f;
    CopyF32(&sp34.z, &self->actor.world.pos.z);
    func_800B3030(play, &sp34, &gZeroVec3f, &gZeroVec3f, 150, -10, 2, 11);
    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
    self->actionFunc = func_808D1F7C;
}

void func_808D2764(EnFloormas* self, PlayState* play) {
    EnFloormas* parent;
    EnFloormas* child;
    s32 phi_a2 = 0;
    f32 temp_f2;

    if (self->unk_194 != 0) {
        self->unk_194--;
    }

    parent = (EnFloormas*)self->actor.parent;
    child = (EnFloormas*)self->actor.child;
    if (self->unk_194 == 0) {
        if (parent->actionFunc != func_808D2AA8) {
            func_808D1ED4(parent, play);
        }
        if (child->actionFunc != func_808D2AA8) {
            func_808D1ED4(child, play);
        }
    } else {
        if ((parent->actionFunc != func_808D2AA8) && (parent->actionFunc != func_808D1F7C)) {
            phi_a2 = 1;
        }

        if ((child->actionFunc != func_808D2AA8) && (child->actionFunc != func_808D1F7C)) {
            phi_a2++;
        }
    }

    temp_f2 = self->actor.scale.x;

    if (phi_a2 == 1) {
        Math_StepToF(&self->actor.scale.x, 0.007f, 0.0005f);
    } else if (phi_a2 == 0) {
        Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f);
    }

    self->actor.scale.y = self->actor.scale.z = self->actor.scale.x;

    if (((temp_f2 == 0.007f) || (temp_f2 == 0.004f)) && (temp_f2 != self->actor.scale.x)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_FLOORMASTER_EXPAND);
    }

    self->collider.dim.radius = (s16)(sEnFloormasCylinderInit.dim.radius * 100.0f * self->actor.scale.x);
    self->collider.dim.height = (s16)(sEnFloormasCylinderInit.dim.height * 100.0f * self->actor.scale.x);

    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.scale.x >= 0.01f) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            func_808D0908(self);
            self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
            self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            self->actor.params = ENFLOORMAS_GET_7FFF_0;
            self->actor.colChkInfo.health = sEnFloormasColChkInfoInit.health;
            FUN_00443f30(self);
        } else if (self->unk_18E == 0) {
            FUN_0050f550(&self->skelAnime, FLOORMAS_ANIM_TAP_FINGER);
            self->unk_18E = 1;
        } else {
            FUN_0050f550(&self->skelAnime, FLOORMAS_ANIM_IDLE);
            self->unk_18E = 0;
        }
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_FLOORMASTER_RESTORE);
}
}
