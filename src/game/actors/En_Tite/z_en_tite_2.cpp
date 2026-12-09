/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tite/z_en_tite.c: func_80893A9C, which
 * MM3D calls out of line from func_80894454 (z_en_tite.cpp), with func_80893A34, func_80893FD0 and func_808956B8
 * inlined into it. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_808956B8, which
 * sets the gravity before the collider (mm sets it last) and whose timer is 600 (mm's 400).
 * func_80895A10 (NON_MATCHING by one multiply's operand order) is here too (z_en_tite_4.cpp's func_80895D08 calls it
 * out of line): Animation_Change is FUN_0046bf8c with the animation's index and Rand_S16Offset is FUN_001f7488. */
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

static s32 func_80893A34(EnTite* self, PlayState* play) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId) == FLOOR_TYPE_5)) {
        return true;
    }
    return false;
}

static void func_80893FD0(EnTite* self) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_00083C);
    self->actor.velocity.y = 0.0f;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = func_80894024;
}

static void func_808956B8(EnTite* self) {
    self->unk_2BC = 600;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->actor.gravity = -1.0f;
    self->collider.base.colMaterial = COL_MATERIAL_HARD;
    self->collider.base.acFlags |= AC_HARD;
    self->actionFunc = func_80895738;
}

void func_80893A9C(EnTite* self, PlayState* play) {
    if (func_80893A34(self, play)) {
        func_808956B8(self);
    } else {
        func_80893FD0(self);
    }
}

#ifdef NON_MATCHING
// The game's smulbb takes rand as its first operand; armcc puts the -1/1 first whichever order the C has. The rest
// matches.
void func_80895A10(EnTite* self) {
    s32 pad;
    s16 rand;

    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)ENTITE_ANIM_000A14, 2.0f, 0.0f, 0.0f, ANIMMODE_LOOP, 4.0f);
    self->actor.speed = 0.0f;
    rand = FUN_001f7488(20, 20);
    self->unk_2BC = ((Rand_ZeroOne() < 0.5f) ? -1 : 1) * rand;
    self->actionFunc = func_80895AC0;
}
#endif
}
