/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * func_80AEF2D8. `this` is `self`; calls that take the whole actor take thisx. func_80AEC460 is static: MM3D inlines
 * it. MM3D's: when the room changes, room 1 looks for ACTOR_EN_BSB among the bosses, with the loop mm's
 * z_en_encount4.c uses for that (lines 70 to 79), and any other room forgets it (0x4634C8 to 0x46354C); while it is
 * there as a boss, Dampe can't be targeted, isn't drawn and does nothing (0x463524 to 0x463548, 0x4635B8). FUN_004ab850
 * reads the frame (0x463580) and FUN_001f7488 is a Rand_S16Offset at 3/2 (0x4636A4). FUN_004cfab0, FUN_004cfac0 and
 * FUN_002130a4 stand where mm has SkelAnime_Update, Animation_OnFrame and CollisionCheck_SetOC. */
#include "game/actors/En_Tk/z_en_tk.h"

extern "C" {

static void func_80AEC460(EnTk* self) {
    if (DECR(self->unk_2C4) == 0) {
        self->unk_2C2++;
        if (self->unk_2C2 >= 3) {
            self->unk_2C0--;
            if (self->unk_2C0 < 0) {
                self->unk_2C4 = FUN_001f7488(30, 30);
                self->unk_2C0 = 2;
                if (Rand_ZeroOne() > 0.5f) {
                    self->unk_2C0++;
                }
            }
            self->unk_2C2 = 0;
        }
    }
}

void func_80AEF2D8(Actor* thisx, PlayState* play) {
    EnTk* self = (EnTk*)thisx;

    if (play->roomNum != play->prevRoomNum) {
        if (play->roomNum == 1) {
            Actor* actor = play->actorCtx.actorLists[ACTORCAT_BOSS].head;

            while (actor != NULL) {
                if (actor->id != ACTOR_EN_BSB) {
                    actor = actor->next;
                    continue;
                }

                self->unk_C88 = actor;
                break;
            }
        } else {
            self->unk_C88 = NULL;
        }
    }

    if (self->unk_C88 != NULL) {
        if (self->unk_C88->update == NULL) {
            self->unk_C88 = NULL;
        } else if (self->unk_C88->category == ACTORCAT_BOSS) {
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.draw = NULL;
            return;
        }
    }

    if (self->actor.draw != NULL) {
        Collider_UpdateCylinder(thisx, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }

    self->animCurFrame = FUN_004ab850(&self->skelAnime);
    FUN_004cfab0(&self->skelAnime);

    if ((self->actor.draw != NULL) && ((self->animIndex == 0) || (self->animIndex == 1)) &&
        (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 24.0f, 2.0f / 3))) {
        Actor_PlaySfx(thisx, NA_SE_EN_GOLON_WALK);
    }

    self->actionFunc(self, play);

    Actor_MoveWithGravity(thisx);
    Actor_UpdateBgCheckInfo(play, thisx, 10.0f, 10.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    func_80AEC460(self);
}

#ifdef NON_MATCHING
// 4 words off: the registers of 0 and of msgMode's address (0x2762B4). MM3D also closes the message window;
// FUN_004e7b60 stands where mm has func_80AEDE10.
void func_80AECA90(EnTk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        play->msgCtx.msgMode = MSGMODE_NONE;
        play->msgCtx.msgLength = 0;

        MessageWindow* window = MessageMgr_Get()->window;

        FUN_001d17fc(window, 0);
        window->unk_428 = 255;
        FUN_004e7b60(self, play);
    } else if (self->actor.xzDistToPlayer < 100.0f) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
#endif
}
