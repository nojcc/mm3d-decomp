/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * EnBigslime_FrozenGround, with mm's functions inlined. `this` is `self`. MM3D's: the timers are 60 and 30
 * (0x2C4010, 0x2C4018; mm's 40 and 20), EnBigslime_AddIceShardEffect makes no shards, playSpeed is set first
 * (0x2C4100), and each vertex is written twice, through two pointers to the same vertices (0x2C4180). */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

#ifdef NON_MATCHING
// About 48 words off: the game walks the vertices with post-indexed loads (0x2C4164) and stores playSpeed through the
// skeleton's address (0x2C4100).
static void EnBigslime_InitShockwave(EnBigslime* self, PlayState* play) {
    play->lightSettingOverride = 3;
    Math_Vec3f_Copy(&self->frozenPos, &self->actor.world.pos);
    self->frozenPos.y = GBT_ROOM_5_MIN_Y;
    self->shockwaveAlpha = 235;
    self->shockwaveScale = 0.025f;
}

static void EnBigslime_AddIceShardEffect(EnBigslime* self, PlayState* play) {
    Actor_PlaySfx(&self->actor, NA_SE_EV_ICE_BROKEN);
    EnBigslime_InitShockwave(self, play);
}

static void EnBigslime_SetTargetVtxToStaticVtx(EnBigslime* self) {
    Vec3f* targetVtx = self->targetVtx[self->dynamicVtxState];
    Vec3f* targetVtxCopy = self->targetVtx[self->dynamicVtxState];
    Vec3f* staticVtx;
    s32 i;

    for (i = 0; i < BIGSLIME_NUM_VTX; i++) {
        staticVtx = &self->staticVtx[i];
        CopyF32(&targetVtx[i].x, &staticVtx->x);
        CopyF32(&targetVtxCopy[i].x, &targetVtx[i].x);
        CopyF32(&targetVtx[i].z, &staticVtx->z);
        CopyF32(&targetVtxCopy[i].z, &targetVtx[i].z);
        CopyF32(&targetVtx[i].y, &staticVtx->y);
        CopyF32(&targetVtxCopy[i].y, &targetVtx[i].y);
    }
}

static void EnBigslime_SetTargetVtxFromPreFrozen(EnBigslime* self) {
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->bigslimeCollider[0].base.acFlags |= AC_ON;
    self->actionFunc = self->actionFuncStored;
    if (self->actionFunc == FUN_0055c84c) {
        self->bigslimeCollider[0].base.atFlags |= AT_ON;
        FUN_00469940(self);
    } else if (self->actionFunc == FUN_00522288) {
        if (self->riseCounter == 0) {
            FUN_0043cee0(self);
        } else if (self->riseCounter == 1) {
            FUN_0043d1d8(self);
        } else {
            EnBigslime_SetTargetVtxToStaticVtx(self);
        }
    }
}

void EnBigslime_FrozenGround(EnBigslime* self, PlayState* play) {
    f32 invFreezerTimer;
    s32 randSign;
    f32 randFloat;

    self->freezeTimer--;
    if (self->freezeTimer == 0) {
        EnBigslime_AddIceShardEffect(self, play);
        EnBigslime_SetTargetVtxFromPreFrozen(self);
    } else if (self->freezeTimer == 60) {
        Math_Vec3f_Copy(&self->frozenPos, &self->actor.world.pos);
    } else if ((self->freezeTimer < 30) || ((self->freezeTimer < 60) && ((self->freezeTimer % 2) != 0))) {
        invFreezerTimer = 1.0f / self->freezeTimer;

        randFloat = Rand_ZeroFloat(4.0f * invFreezerTimer) + (1.0f + invFreezerTimer);
        randSign = Rand_ZeroOne() < 0.5f ? -1 : 1;
        self->actor.world.pos.x = randFloat * randSign + self->frozenPos.x;

        randFloat = Rand_ZeroFloat(4.0f * invFreezerTimer) + (1.0f + invFreezerTimer);
        randSign = Rand_ZeroOne() < 0.5f ? -1 : 1;
        self->actor.world.pos.z = randFloat * randSign + self->frozenPos.z;
    }
}
#endif
}
