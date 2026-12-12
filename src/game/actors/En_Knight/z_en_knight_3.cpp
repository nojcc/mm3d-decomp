/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_SetupJumpAttack. `this` is `self`. unk_10C4 picks animation 25, otherwise 80. The morph is
 * FUN_00515538 and the last frame is FUN_00240c08. The lunge is FUN_00226120 plus an inlined
 * Matrix_MultVecZ of KREG(49) + 7, and only its x and z are kept. The timer is 23, mm's 15. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off, same length. Play is in r7 and the this+0x1000 base in r6; the game has play in r6 and the base in
// r7, and it loads the yaw before the action. unk_10C4 picks animation 25, otherwise 80. The timer is 23, mm's 15.
// The lunge is KREG(49) + 7 and only its x and z are kept.

// mm's Matrix_MultVecZ, on a matrix of the caller's. Only x and z are used here.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

void EnKnight_SetupJumpAttack(EnKnight* self, PlayState* play) {
    s32 i;
    Vec3f translation;
    MtxF mtx;

    if (self->actor.xzDistToPlayer <= 200.0f) {
        s32 anim = 80;

        if (self->unk_10C4 != 0) {
            anim = 25;
        }
        FUN_00515538(&self->skelAnime, (struct AnimationHeader*)anim, -3.0f);
        self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)anim);
        self->actionFunc = EnKnight_JumpAttack;
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->yawToPlayer));
        Matrix_MultVecZ(&mtx, KREG(49) + 7.0f, &translation);
        self->animMovementX = translation.x;
        self->animMovementZ = translation.z;
        self->actor.velocity.y = 10.0f;
        Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
        self->timers[0] = 23;

        for (i = 0; i < 5; i++) {
            EnKnight_SpawnDustAtFeet(self, play, 0);
        }
    }
}
#endif
}
