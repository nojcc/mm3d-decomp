/* armcc 5.04 b82. func_80A32984 is NON_MATCHING: see the comment on it. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr/z_en_pr.c:
 * func_80A32984. Its own file, so z_en_pr.cpp's func_80A324E0 stays out of line. Its own static
 * func_80A32AF8, which MM3D inlines. Body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. func_80A32AF8 sets the play speed to 3.0f (mm: 2.0f). */
#include "game/actors/En_Pr/z_en_pr.h"

extern "C" {

#ifdef NON_MATCHING
// this stays in r5 where the game keeps it in r4, and the this+0x600 base is the other way round. The inlined
// func_80A32AF8 also stores playSpeed after unk_206; the game stores playSpeed first.
static void func_80A32AF8(EnPr* self) {
    self->unk_206 = 4;
    self->skelAnime.unk_3C.playSpeed = 3.0f;
    self->actionFunc = func_80A32B20;
}

void func_80A32984(EnPr* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags1 & PLAYER_STATE1_8000000) && (self->unk_20E == 0)) {
        self->unk_22C = self->actor.world.rot.y;
        func_80A32AF8(self);
    } else if (!func_80A325E4(self)) {
        if (func_80A324E0(self, play)) {
            self->unk_22C += 0x1000;
        } else {
            if (self->animIndex != ENPR_ANIM_0) {
                EnPr_ChangeAnim(self, ENPR_ANIM_0);
            }
            self->unk_206 = 3;
            self->actionFunc = func_80A32A40;
        }
    }
}
#endif
}
