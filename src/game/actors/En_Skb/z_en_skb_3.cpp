/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Skb/z_en_skb.c.
 * FUN_00268d9c (0x268D9C) and FUN_00268ef8 (0x268EF8) are mm's func_8099533C and func_8099544C, two functions with the
 * same body there too, with func_80994F7C inlined. func_80995244 sets the first for state 9 and the second for state
 * 10, as mm's does. `this` is `self`. MM3D's: Tatl's hint and the text id are cleared first (0x268DFC to 0x268E0C), and
 * func_80994F7C tests the mask again (0x268E24). FUN_00367d50 is mm's func_809964A0, and waits 28 frames where mm waits
 * 19 (0x367D5C). func_80996474 is static: MM3D inlines it. */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

static inline void func_80994F7C(EnSkb* self, PlayState* play) {
    if (Player_GetMask(play) == PLAYER_MASK_CAPTAIN) {
        if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->unk_FDA = 1;
            if (self->unk_FD8 == 1) {
                Message_StartTextbox(play, 0x13F8, &self->actor);
            } else {
                Message_StartTextbox(play, 0x13F6, &self->actor);
                self->unk_FD8 = 1;
            }
            self->actionFunc = FUN_002e7fa8;
            self->actor.speed = 0.0f;
        } else if (Actor_IsFacingPlayer(&self->actor, 0x2AAA) && !(self->collider.base.acFlags & AC_HIT)) {
            Actor_OfferTalk(&self->actor, play, 100.0f);
        }
    }
}

void FUN_00268d9c(EnSkb* self, PlayState* play) {
    if (Player_GetMask(play) == PLAYER_MASK_CAPTAIN) {
        self->actor.hintId = TATL_HINT_ID_NONE;
        self->actor.textId = 0;
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        func_80994F7C(self, play);
    } else if (Actor_IsFacingPlayer(&self->actor, 0x2AAA) && (self->actor.xzDistToPlayer < 200.0f)) {
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.colChkInfo.mass = MASS_HEAVY;
        func_8099571C(self);
    }
}

void FUN_00268ef8(EnSkb* self, PlayState* play) {
    if (Player_GetMask(play) == PLAYER_MASK_CAPTAIN) {
        self->actor.hintId = TATL_HINT_ID_NONE;
        self->actor.textId = 0;
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        func_80994F7C(self, play);
    } else if (Actor_IsFacingPlayer(&self->actor, 0x2AAA) && (self->actor.xzDistToPlayer < 200.0f)) {
        self->actor.hintId = TATL_HINT_ID_STALCHILD;
        self->actor.colChkInfo.mass = MASS_HEAVY;
        func_8099571C(self);
    }
}

static void func_80996474(EnSkb* self) {
    self->unk_FC8 = 0;
    self->actor.draw = NULL;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = FUN_00367d50;
}

void func_80996284(EnSkb* self, PlayState* play) {
    if (!(self->unk_FD0 & 0x80)) {
        return;
    }
    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x10);
    func_80996474(self);
}

void FUN_00367d50(EnSkb* self, PlayState* play) {
    if (self->unk_FC8++ > 27) {
        Actor_Kill(&self->actor);
    }
}
}
