/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d. func_80B712FC and func_80B71488 are static: MM3D inlines them into func_80B7123C, whose color
 * filter is MM3D's own (intensity 160 for 21 frames, where mm has 255 for 8). */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

void func_80B723F8(EnRailSkb* self) {
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.textId = 0;
}

static void func_80B712FC(EnRailSkb* self) {
    self->unk_3F2 = 0;
    self->actionFunc = func_80B71314;
}

static void func_80B71488(EnRailSkb* self) {
    self->unk_402 |= 0x40;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->unk_2E0 != 0) {
        self->unk_2E4 = self->unk_2E0 - 1;
    } else {
        self->unk_2E4 = self->unk_2E8 - 1;
    }
    self->actionFunc = func_80B714D8;
}

void func_80B7123C(EnRailSkb* self, PlayState* play) {
    if (self->drawDmgEffTimer == 0) {
        self->drawDmgEffTimer = 0;
        self->drawDmgEffScale = 0.0f;
        self->drawDmgEffAlpha = 0.0f;
        if (self->actor.colChkInfo.health != 0) {
            Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_3);
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_DAMAGE);
            self->unk_402 |= 1;
            func_80B712FC(self);
        } else {
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EN_STALKID_DEAD);
            func_80B71488(self);
        }
    }
}
}
