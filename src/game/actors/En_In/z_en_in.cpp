/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_In/z_en_in.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and FUN_003b9678's talk radius,
 * which is 9999 in MM3D where the N64 game has 200.
 * func_808F3C40, func_808F3D40 and func_808F3B40 offer milk, the Garo mask and milk. The candidate list names
 * 0x376EEC and 0x377004 both func_808F3B40; the text ids say 0x376EEC is func_808F3C40 and 0x377004 is
 * func_808F3B40. 0x376EEC and 0x377004 are FUN_00376eec and FUN_00377004: each shape has another copy. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void func_808F395C(EnIn* self, PlayState* play) {
    if (self->unkF78 == WEEKEVENTREG_HORSE_RACE_STATE_END) {
        self->actionFunc = func_808F5A94;
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_808F5A34;
        self->unkF54 = 1;
    } else {
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
}

void FUN_003b9678(EnIn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->unkF54 = 1;
        self->actionFunc = func_808F5A94;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 9999.0f, PLAYER_IA_MINUS1);
    }
}
void func_808F3690(EnIn* self, PlayState* play) {
    s16 sp36;
    Vec3f sp28;

    Math_SmoothStepToF(&self->actor.speed, 1.0f, 0.4f, 1000.0f, 0.0f);
    sp36 = self->actor.speed * 400.0f;
    if (SubS_CopyPointFromPath(self->path, self->unk244, &sp28) && SubS_MoveActorToPoint(&self->actor, &sp28, sp36)) {
        self->unk244++;
        if (self->unk244 >= self->path->count) {
            self->unk244 = 0;
        }
    }
}

void func_808F5A94(EnIn* self, PlayState* play) {
    if (Horse_IsActive(play, &play->actorCtx)) {
        if (gCommonData.save.day == 3) {
            func_808F5728(play, self, 7, &self->unkF54);
        } else {
            func_808F5728(play, self, 3, &self->unkF54);
        }
    } else {
        if (gCommonData.save.day == 3) {
            func_808F5728(play, self, 5, &self->unkF54);
        } else {
            func_808F5728(play, self, 1, &self->unkF54);
        }
    }
}

// mm's func_808F3C40. Named FUN_00376eec: two game copies share this code shape.
void FUN_00376eec(EnIn* self, PlayState* play) {
    u16 textId;

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = FUN_003b9678;
        textId = (gCommonData.save.day != 3) ? 0x346A : 0x3492;
        self->actor.textId = textId;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MILK, 500.0f, 100.0f);
    }
}

void func_808F3D40(EnIn* self, PlayState* play) {
    u16 textId;

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = FUN_003b96d0;
        textId = (gCommonData.save.day != 3) ? 0x347D : 0x34A0;
        self->actor.textId = textId;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MASK_GARO, 500.0f, 100.0f);
    }
}

// mm's func_808F3B40. Named FUN_00377004: two game copies share this code shape.
void FUN_00377004(EnIn* self, PlayState* play) {
    u16 textId;

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = FUN_003b9728;
        textId = (gCommonData.save.day != 3) ? 0x3481 : 0x34A4;
        self->actor.textId = textId;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MILK, 500.0f, 100.0f);
    }
}

#define NA_SE_VO_IN_LOST 0x100084E
#define NA_SE_VO_IN_JOY0 0x1000875

#ifdef NON_MATCHING
// 9 words off, one long. The voice counter's else tests < 3, so armcc compares with 3; the game's one compare with 2
// covers the increment, the voices and the return. Also checks week-event 132 bit 2 or Madame Aroma's drink.
void func_808F5C98(EnIn* self, PlayState* play) {
    if (self->unkF78 == WEEKEVENTREG_HORSE_RACE_STATE_END) {
        self->actionFunc = func_808F5B58;
    }
    if (((Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER) && CHECK_WEEKEVENTREG(WEEKEVENTREG_63_40)) ||
        CHECK_WEEKEVENTREG(WEEKEVENTREG_56_08)) {
        if (gCommonData.save.day != 3) {
            func_808F5728(play, self, 2, &self->unkF54);
        } else {
            func_808F5728(play, self, 6, &self->unkF54);
        }
    }
    if (((Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER) && CHECK_WEEKEVENTREG(WEEKEVENTREG_132_02)) ||
        Inventory_HasItemInBottle(ITEM_OBABA_DRINK)) {
        self->actionFunc = func_808F5B58;
    }
    if (self->unkF70 == 2) {
        if (self->unkF78 == WEEKEVENTREG_HORSE_RACE_STATE_2) {
            Actor_PlaySfx(&self->actor, NA_SE_VO_IN_LOST);
        } else {
            Actor_PlaySfx(&self->actor, NA_SE_VO_IN_JOY0);
        }
        self->unkF70 = 3;
    } else if (self->unkF70 < 3) {
        self->unkF70++;
    }
}
#endif
}
