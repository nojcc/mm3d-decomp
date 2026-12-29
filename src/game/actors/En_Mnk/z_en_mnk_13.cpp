/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * FUN_003ec1b8, mm's EnMnk_Monkey_WaitToTalkAfterApproach, and func_80AB61E8, with EnMnk_StartNextPath inlined. `this`
 * is `self`. MM3D's: the skeleton is updated by FUN_004cfab0 (0x3EC1CC, 0x3EBE80). */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// About 28 words off: the game shifts the type before it compares it, and has that branch out of line (0x3EC250).
static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

void FUN_003ec1b8(EnMnk* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    FUN_00388b80(self, play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDECHAMBER) {
            EnMnk_Monkey_SetAnim(self, 2);
        } else {
            EnMnk_Monkey_SetAnim(self, 5);
        }
        self->unk_3E0 = 6;
        self->actionFunc = FUN_00417b9c;
        if (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor));
        }
    } else if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) &&
               (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
               Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    } else if (self->actor.xzDistToPlayer > 150.0f) {
        EnMnk_Monkey_SetAnim(self, 1);
        self->flags |= MONKEY_FLAGS_10;
        self->actionFunc = EnMnk_Monkey_UnapproachPlayer;
    } else if (self->actor.xzDistToPlayer < 100.0f) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif

#ifdef NON_MATCHING
// About 31 words off: the game keeps the actor in two registers (0x3EBD3C, 0x3EBE68).
static void EnMnk_StartNextPath(EnMnk* self, PlayState* play) {
    s32 pathIndex;

    EnMnk_Monkey_SetAnim(self, 1);
    pathIndex = self->pathIndex;
    self->actor.speed = 0.0f;
    if (pathIndex != PATH_INDEX_NONE) {
        self->path = &play->setupPathList[pathIndex];
    } else {
        self->path = NULL;
    }
}

void func_80AB61E8(EnMnk* self, PlayState* play) {
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 2, 0xBB8, 0xC8);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x7D9:
                Message_ContinueTextbox(play, 0x7DA);
                EnMnk_Monkey_SetAnim(self, 3);
                break;

            case 0x7DA:
                Message_ContinueTextbox(play, 0x7DB);
                EnMnk_Monkey_SetAnim(self, 2);
                break;

            case 0x7DB:
                Message_CloseTextbox(play);
                EnMnk_StartNextPath(self, play);
                self->destPointIndex = 0;
                self->actionFunc = func_80AB60FC;
                self->actor.velocity.y = -20.0f;
                self->actor.terminalVelocity = -20.0f;
                break;

            default:
                break;
        }
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif
}
