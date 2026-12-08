/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c: EnHorse_Idle,
 * which calls EnHorse_StartMovingAnimation out of line where z_en_horse.cpp's copy would be inlined, with its inlined
 * helpers func_8087C288, func_8087C2B8 and func_8087C38C. Bodies as mm's but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's: EnHorse_Idle plays the neigh at the horse's world.pos (mm's projectedPos) and
 * starts MM3D's ENHORSE_ANIM_GALLOP (7, mm's literal 6), and MM3D's sIdleAnimIndices are bytes (mm's s32).
 * func_8087C288 calls FUN_0019048c, MM3D's SkinMatrix_Vec3fMtxFMultXYZW. func_8087C38C's w threshold is 0.0001f
 * (mm's 0.008f). func_8087C2B8 is MM3D's culling-volume test FUN_00190d48, which returns 0 inside, where mm's
 * writes the test out and returns true inside.
 */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

static void func_8087C288(PlayState* play, Vec3f* arg1, Vec3f* arg2, f32* arg3) {
    FUN_0019048c(play->viewProjectionMtxF, arg1, arg2, arg3);
}

static bool func_8087C2B8(PlayState* play, EnHorse* self, Vec3f* arg2, f32 arg3) {
    return !FUN_00190d48(play, arg2, self->actor.cullingVolumeDistance, self->actor.cullingVolumeScale,
                         self->actor.cullingVolumeDownward, arg3);
}

static bool func_8087C38C(PlayState* play, EnHorse* self, Vec3f* arg2) {
    Vec3f sp24;
    f32 sp20;
    f32 eyeDist;

    func_8087C288(play, arg2, &sp24, &sp20);

    if (fabsf(sp20) < 0.0001f) {
        return false;
    }

    eyeDist = Math3D_Vec3f_DistXYZ(arg2, &play->view.eye);

    return func_8087C2B8(play, self, &sp24, sp20) || (eyeDist < 100.0f);
}

void EnHorse_Idle(EnHorse* self, PlayState* play) {
    self->actor.speed = 0.0f;
    EnHorse_IdleAnimSounds(self, play);

    if (gHorsePlayedEponasSong && (self->type == HORSE_TYPE_2)) {
        gHorsePlayedEponasSong = false;
        if (!func_8087C38C(play, self, &self->actor.world.pos)) {
            if (EnHorse_Spawn(self, play)) {
                if (self->type == HORSE_TYPE_2) {
                    Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_NEIGH);
                } else {
                    Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_NEIGH);
                }
                self->followTimer = 0;
                EnHorse_SetFollowAnimation(self, play);
            }
        } else {
            if (self->type == HORSE_TYPE_2) {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_NEIGH);
            } else {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_NEIGH);
            }
            self->followTimer = 0;
            EnHorse_StartMovingAnimation(self, ENHORSE_ANIM_GALLOP, -3.0f, 0.0f);
        }
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        s32 idleAnimIndex = 0;

        if (self->animIndex != ENHORSE_ANIM_IDLE) {
            if (self->animIndex == ENHORSE_ANIM_WHINNY) {
                idleAnimIndex = 1;
            } else if (self->animIndex == ENHORSE_ANIM_REARING) {
                idleAnimIndex = 2;
            }
        }
        // Play one of the two other idle animations
        EnHorse_PlayIdleAnimation(self, sIdleAnimIndices[((Rand_ZeroOne() > 0.5f) ? 0 : 1) + idleAnimIndex * 2], 0.0f,
                                  0.0f);
    }
}
}
