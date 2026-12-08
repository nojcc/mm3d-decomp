/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tru/z_en_tru.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A873B8
 * (static: MM3D inlines it) faces Link within 0x1700 (mm's 0x1600), and while Koume tries to get up she raises
 * her dust (func_80A86460) at frame 22 of that animation and lies back down at its end (mm raises the dust after
 * the change at its end). Animation_OnFrame is FUN_0022dc60 (MM3D's third argument, 2/3) and Rand_S16Offset is
 * FUN_001f7488.
 * func_80A881E0 raises Koume's dust (func_80A86460) only when EnTru_ChangeAnim changes the animation (mm raises it
 * unconditionally after the change).
 */
#include "game/actors/En_Tru/z_en_tru.h"

extern "C" {

static s32 func_80A873B8(EnTru* self) {
    s16 yDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    s32 ret;

    if ((u16)ABS_ALT(yDiff) < 0x1700) {
        ret = true;
    } else {
        ret = false;
    }
    return ret;
}

void func_80A87FD0(EnTru* self, PlayState* play) {
    if (self->actor.draw != NULL) {
        if ((self->unk_34E & 0x80) || CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            if (func_80A873B8(self)) {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
            } else {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
            }
        } else if (self->unk_34E & 0x40) {
            if (func_80A873B8(self)) {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
            } else {
                SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
            }

            if (self->animIndex == KOUME_ANIM_TRY_GET_UP) {
                if (FUN_0022dc60(&self->skelAnime, 22.0f, 2.0f / 3)) {
                    func_80A86460(self);
                } else if (FUN_0022dc60(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
                    self->unk_362 = FUN_001f7488(40, 20);
                    EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN_MORPH);
                }
            } else if (DECR(self->unk_362) == 0) {
                EnTru_ChangeAnim(self, KOUME_ANIM_TRY_GET_UP);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED) &&
                   (fabsf(self->actor.playerHeightRel) < 10.0f) && (self->actor.xzDistToPlayer < 140.0f)) {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_AUTO, SUBS_OFFER_MODE_MASK);
            self->unk_34E |= 0x1040;
            self->unk_362 = FUN_001f7488(40, 20);
        } else if (func_80A873B8(self)) {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        } else {
            SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        }
    }
}

void func_80A881E0(EnTru* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        if (player->transformation != PLAYER_FORM_HUMAN) {
            self->unk_34E |= 0x80;
        }

        if (CutsceneManager_GetCurrentCsId() != CS_ID_NONE) {
            CutsceneManager_Stop(CutsceneManager_GetCurrentCsId());
        }

        if (!(self->unk_34E & 0x40) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN);
        } else if (self->unk_34E & 0x80) {
            if (EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_LYING_DOWN)) {
                func_80A86460(self);
            }
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
            EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_HEAD_UP_MORPH);
        }

        SubS_SetOfferMode(&self->unk_34E, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        self->unk_34E &= ~(0x1000 | 0x8);
        self->unk_34E |= 0x10;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        self->msgScriptPos = 0;
        self->actionFunc = func_80A87FD0;
    }
}
}
