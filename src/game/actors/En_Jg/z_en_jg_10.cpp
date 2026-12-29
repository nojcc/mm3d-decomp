/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_SetupTalk as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void EnJg_SetupTalk(EnJg* self, PlayState* play) {
    switch (self->textId) {
        case 0xDAC: // What was I doing?
            self->animIndex = EN_JG_ANIM_SHAKING_HEAD;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = FUN_00244090;
            break;

        case 0xDAD: // I must hurry!
            self->animIndex = EN_JG_ANIM_SURPRISE_START;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = EnJg_AlternateTalkOrWalkInPlace;
            break;

        case 0xDB7: // You're Darmani!
            self->animIndex = EN_JG_ANIM_SURPRISE_START;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = FUN_00244090;
            break;

        case 0xDAE: // Do you have business with the Elder?
        case 0xDB3: // As Elder, I must do something
        case 0xDB6: // "Hunh???"
        case 0xDBA: // I've been made a fool of!
        case 0xDBD: // "...What?"
        case 0xDC4: // It's so cold I can't play
            self->animIndex = EN_JG_ANIM_IDLE;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = FUN_00244090;
            break;

        case 0xDB0: // It's this cold snap
        case 0xDBB: // If I can see past the illusion, you'll vanish
        case 0xDBC: // Following me won't do you any good
        case 0xDC6: // I am counting on you
            self->animIndex = EN_JG_ANIM_ANGRY;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = FUN_00244090;
            break;

        case 0xDB4: // This is our problem (first)
        case 0xDB5: // This is our problem (repeat)
            self->animIndex = EN_JG_ANIM_WAVING;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnJgAnimationInfo, self->animIndex);
            self->actionFunc = FUN_00244090;
            break;

        default:
            break;
    }
}
}
