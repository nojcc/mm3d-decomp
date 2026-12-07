/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, the order of
 * EnHorse_RandomOffset's multiplications' operands, which is MM3D's, and MM3D's func_80884604: it plays the gallop
 * sound every 17 frames where mm's does every 11 (20 fps to 30 fps), and func_8087C1C0, static because MM3D inlines
 * it, plays it at the horse's world.pos where mm's plays it at its projectedPos. MM3D's animations are indices, and
 * Animation_GetLastFrame is FUN_00240c08, which takes the skeleton too. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void EnHorse_RandomOffset(Vec3f* src, f32 dist, Vec3f* dst) {
    dst->x = (((2.0f * dist) * Rand_ZeroOne()) + src->x) - dist;
    dst->y = (((2.0f * dist) * Rand_ZeroOne()) + src->y) - dist;
    dst->z = (((2.0f * dist) * Rand_ZeroOne()) + src->z) - dist;
}

#ifdef NON_MATCHING
// EnHorse_StartMovingAnimation: 3 words off, the literal pool's order only (MM3D puts 1.5f before sAnimationHeaders,
// which is likely this file's own data in MM3D). MM3D's animIndex is a byte, it also moves on a ninth animation, and it
// plays these at 1.5 times mm's speed.
void EnHorse_StartMovingAnimation(EnHorse* self, u8 animIndex, f32 morphFrames, f32 startFrames) {
    self->action = ENHORSE_ACTION_FOLLOW_PLAYER;
    self->stateFlags &= ~ENHORSE_TURNING_TO_PLAYER;

    if ((animIndex != ENHORSE_ANIM_TROT) && (animIndex != ENHORSE_ANIM_GALLOP) && (animIndex != ENHORSE_ANIM_9) &&
        (animIndex != ENHORSE_ANIM_WALK)) {
        animIndex = ENHORSE_ANIM_WALK;
    }

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, startFrames,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     morphFrames);
    } else {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, startFrames,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     0.0f);
    }
}
#endif

#ifdef NON_MATCHING
// 19 words off.
void EnHorse_ResolveCollision(EnHorse* self, PlayState* play, CollisionPoly* colPoly) {
    f32 dist;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 offset;

    nx = COLPOLY_GET_NORMAL(colPoly->normal.x);
    ny = COLPOLY_GET_NORMAL(colPoly->normal.y);
    nz = COLPOLY_GET_NORMAL(colPoly->normal.z);

    if (!(Math_CosS(BINANG_ROT180(self->actor.world.rot.y - Math_Atan2S(colPoly->normal.x, colPoly->normal.z))) <
          0.7071f)) { // cos(45 degrees)
        dist = Math3D_DistPlaneToPos(nx, ny, nz, colPoly->dist, &self->actor.world.pos);
        offset = (1.0f / sqrtf(SQ(nx) + SQ(nz)));
        offset = (30.0f - dist) * offset;
        self->actor.world.pos.x += offset * nx;
        self->actor.world.pos.z += offset * nz;
    }
}
#endif

static void func_8087C1C0(EnHorse* self) {
    if (self->type == HORSE_TYPE_2) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
    } else {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
    }
}

void func_80884604(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0), ANIMMODE_ONCE, 0.0f);
    }

    if (((s32)self->curFrame % 17) == 0) {
        func_8087C1C0(self);
    }
}
}
