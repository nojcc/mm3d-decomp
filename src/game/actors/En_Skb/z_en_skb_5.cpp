/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Skb/z_en_skb.c.
 * FUN_003d5438 (0x3D5438), mm's func_80995068. `this` is `self`; unk_FD6, unk_FD8 and unk_FDA are mm's unk_3DE, unk_3E0
 * and unk_3E2. MM3D's: without the Captain's Hat on entry the Stalchild turns hostile at once (0x3D5450 to 0x3D5484);
 * Actor_ChangeAnimationByInfo, inlined, also sets the skeleton's unk_89 (0x3D5510 to 0x3D5524); the friendly Stalchild
 * gets no hint and text 0, and offers to talk (0x3D5568 to 0x3D55A0); and every other branch that stays ends with the
 * offer too (0x3D55A4). To turn hostile it clears the friendly bits before setting the hostile ones, where mm sets
 * first (0x3D546C, 0x3D5470 and 0x3D5540, 0x3D5548). */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void FUN_003d5438(EnSkb* self, PlayState* play) {
    if (Player_GetMask(play) != PLAYER_MASK_CAPTAIN) {
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.colChkInfo.mass = MASS_HEAVY;
        func_80995A30(self);
        return;
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_FDA = 1;
        if (self->unk_FD8 == 1) {
            Message_StartTextbox(play, 0x13F8, &self->actor);
            if (self->unk_FD6 == 2) {
                ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 11);
            }
        } else {
            Message_StartTextbox(play, 0x13F6, &self->actor);
            self->unk_FD8 = 1;
        }
        self->actionFunc = FUN_002e7fa8;
        self->actor.speed = 0.0f;
    } else if (Player_GetMask(play) != PLAYER_MASK_CAPTAIN) {
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.colChkInfo.mass = MASS_HEAVY;
        func_80995A30(self);
    } else {
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->actor.hintId = TATL_HINT_ID_NONE;
        self->actor.textId = 0;
        if (!(self->collider.base.acFlags & AC_HIT)) {
            Actor_OfferTalk(&self->actor, play, 100.0f);
        }
    }

    if (!(self->collider.base.acFlags & AC_HIT)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
