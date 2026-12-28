/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * FUN_00322344 is mm's func_80B51698 without its test of the current frame against the last: it still asks for the
 * last frame (0x322368) and does not use it. FUN_00503698 stands in for Actor_ChangeAnimationByInfo. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

void func_80B525E0(EnGk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_31C = 0xE92;
        Message_StartTextbox(play, self->unk_31C, &self->actor);
        self->actionFunc = func_80B52430;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void FUN_00322344(EnGk* self, PlayState* play) {
    FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[self->animIndex].animation);

    switch (self->animIndex) {
        case ENGK_ANIM_0:
            self->animIndex = ENGK_ANIM_2;
            FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_2);
            self->actionFunc = FUN_00243c5c;
            break;

        case ENGK_ANIM_2:
            self->animIndex = ENGK_ANIM_0;
            FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_0);
            self->actionFunc = FUN_005463b0;
            break;
    }
}
}
