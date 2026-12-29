/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr/z_en_pr.c.
 * func_80A32D28, with func_80A32854 inlined. `this` is `self`. MM3D's playSpeed is 1.5f (mm's 1.0f). */
#include "game/actors/En_Pr/z_en_pr.h"

extern "C" {

#ifdef NON_MATCHING
// 49 words off, one long. GET_PLAYER is the pool literal 0x20DC, loaded in the prologue, and the game keeps
// this+0x400 in fp. The playSpeed 1.5f, the inlined setup and the distance test match.
static void func_80A32854(EnPr* self) {
    if (self->animIndex != ENPR_ANIM_0) {
        EnPr_ChangeAnim(self, ENPR_ANIM_0);
    }
    self->unk_206 = 1;
    self->actionFunc = func_80A3289C;
}

void func_80A32D28(EnPr* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & PLAYER_STATE1_8000000)) {
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        self->actor.speed = 1.0f;
        func_80A32854(self);
    } else {
        Math_SmoothStepToS(&self->unk_22C, self->actor.yawTowardsPlayer, 1 + BREG(49), 0x3E8 + BREG(50), BREG(51));
        func_80A325E4(self);
        self->unk_2B8 = D_80A338C0[GET_PLAYER_FORM] + player->actor.world.pos.y;
        func_80A324E0(self, play);
        if (self->unk_2C8 < sqrtf(SQ(player->actor.world.pos.x - self->actor.home.pos.x) +
                                  SQ(player->actor.world.pos.z - self->actor.home.pos.z))) {
            self->skelAnime.unk_3C.playSpeed = 1.5f;
            self->actor.speed = 1.0f;
            func_80A32854(self);
        }
    }
}
#endif

#ifdef NON_MATCHING
// mm's EnPr_OverrideLimbDraw. 43 words off: the game has the rotation inlined, where
// Mtx_RotateYS calls FUN_00226120. Written out inline it is 6 off.
s32 FUN_002e6714(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnPr* self = (EnPr*)thisx;

    if (limbIndex == 1) {
        Mtx_RotateYS(mtx, self->unk_214, MTXMODE_APPLY);
    }
    return false;
}
#endif
}
