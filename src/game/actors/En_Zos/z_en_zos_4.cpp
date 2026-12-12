/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zos/z_en_zos.c.
 * func_80BBB574, with func_80BBB354 inlined. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. MM3D pauses the message with FUN_00606b1c, reads the text id through Message_GetCurrentTextId,
 * passes ChangeAnim its skip flag and -5.0f, and on 0x124E queues two bombers'-notebook events. */
#include "game/actors/En_Zos/z_en_zos.h"

extern "C" {

#ifdef NON_MATCHING
// 22 off, the game's length. play is kept in r7 here and in r6 in the game, so the yaw copy and the notebook
// id use the other register. The calls and the constants match.
void func_80BBB574(EnZos* self, PlayState* play) {
    if (!(self->unk_2B6 & 0x10)) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }

    if (func_80BBAFFC(self, play)) {
        if (self->unk_2B6 & 0x20) {
            self->unk_2B6 &= ~0x20;
            Message_ContinueTextbox(play, 0x124C);
        }
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x124B:
                if (self->animIndex == EN_ZOS_ANIM_INSPIRED) {
                    FUN_00606b1c(MessageMgr_Get()->window, 1);
                    self->unk_2B6 |= 0x20;
                } else {
                    Message_ContinueTextbox(play, 0x124C);
                }
                break;

            case 0x124C:
                FUN_00606b1c(MessageMgr_Get()->window, 1);
                self->actionFunc = func_80BBB4CC;
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_SLOW_PLAY, ANIMMODE_LOOP, true, -5.0f);
                break;

            case 0x124D:
                self->unk_2B6 &= ~0x10;
                EnZos_ChangeAnim(self, EN_ZOS_ANIM_TALK_HANDS_ON_HIPS, ANIMMODE_LOOP, true, -5.0f);
                Message_ContinueTextbox(play, 0x124E);
                break;

            case 0x124E:
                Message_CloseTextbox(play);
                self->actionFunc = func_80BBB354;
                if (Actor_HasParent(&self->actor, play)) {
                    s32 notebookId = CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_EVAN_HEART_PIECE) ? 0xCF : GI_HEART_PIECE;

                    Message_BombersNotebookQueueEvent(play, 0xD8, notebookId);
                    Message_BombersNotebookQueueEvent(play, 0xD9, notebookId);
                    self->actor.parent = NULL;
                    self->actionFunc = func_80BBB2C4;
                    SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_EVAN_HEART_PIECE);
                    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                    Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
                } else {
                    s32 getItemId;

                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_EVAN_HEART_PIECE)) {
                        getItemId = GI_RUPEE_PURPLE;
                    } else {
                        getItemId = GI_HEART_PIECE;
                    }
                    Actor_OfferGetItem(&self->actor, play, getItemId, 10000.0f, 50.0f);
                }
                break;

            default:
                break;
        }
    }
}
#endif
}
