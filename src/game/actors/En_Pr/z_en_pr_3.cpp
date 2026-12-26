/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr/z_en_pr.c.
 * func_80A32EA4, with func_80A326F0 inlined. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. MM3D reads the frame through FUN_004d19ec, tests health == 0, stores 75 in unk_20A (mm's 50),
 * drops Enemy_StartFinishingBlow, stores speed before unk_206, and tail-calls EnPr_ChangeAnim with 5.
 * func_80A32B20 (NON_MATCHING) inlines func_80A32854 and func_80A32CDC, with playSpeed 1.5f and unk_20A 600. */
#include "game/actors/En_Pr/z_en_pr.h"

extern "C" {

void func_80A32EA4(EnPr* self, PlayState* play) {
    if (FUN_004d19ec(&self->skelAnime) >= self->animEndFrame) {
        if (self->actor.colChkInfo.health == 0) {
            self->unk_206 = 7;
            self->unk_20A = 75;
            self->unk_2C4 = 0.0f;
            self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
            Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLEWALK_DEAD);
            self->unk_216 = 0;
            self->actionFunc = func_80A32F48;
            EnPr_ChangeAnim(self, 5);
        } else {
            if (self->animIndex != ENPR_ANIM_0) {
                EnPr_ChangeAnim(self, ENPR_ANIM_0);
            }
            self->actor.speed = 1.0f;
            self->unk_206 = 0;
            self->actionFunc = func_80A32740;
        }
    }
}

#ifdef NON_MATCHING
// 57 off, the game's length. GET_PLAYER is the pool literal 0x20DC added to play; this computes the address
// with an add. playSpeed is 1.5f (mm's 1.0f) and unk_20A is 600 (mm's 400).
static void func_80A32854(EnPr* self) {
    if (self->animIndex != ENPR_ANIM_0) {
        EnPr_ChangeAnim(self, ENPR_ANIM_0);
    }
    self->unk_206 = 1;
    self->actionFunc = func_80A3289C;
}

static void func_80A32CDC(EnPr* self) {
    EnPr_ChangeAnim(self, ENPR_ANIM_3);
    self->unk_206 = 5;
    self->unk_20A = 600;
    self->unk_2C0 = 0.0f;
    self->actionFunc = func_80A32D28;
}

extern f32 D_80A338C0[]; // 0x681690

void func_80A32B20(EnPr* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.speed = BREG(57) + 3.0f;
    Math_SmoothStepToS(&self->unk_22C, self->actor.yawTowardsPlayer, 1 + BREG(49), 0x3E8 + BREG(50), BREG(51));
    self->unk_2B8 = D_80A338C0[GET_PLAYER_FORM] + player->actor.world.pos.y;
    func_80A324E0(self, play);

    if (!(player->stateFlags1 & PLAYER_STATE1_8000000)) {
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        self->actor.speed = 1.0f;
        func_80A32854(self);
    } else if (self->unk_2C8 < sqrtf(SQ(player->actor.world.pos.x - self->actor.home.pos.x) +
                                     SQ(player->actor.world.pos.z - self->actor.home.pos.z))) {
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        self->actor.speed = 1.0f;
        func_80A32854(self);
    } else if (!func_80A325E4(self) && (self->actor.xzDistToPlayer < 200.0f) &&
               (fabsf(player->actor.world.pos.y - self->actor.world.pos.y) < 80.0f)) {
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        func_80A32CDC(self);
    }
}
#endif
}
