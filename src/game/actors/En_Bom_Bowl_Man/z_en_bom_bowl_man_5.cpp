/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * func_809C4DA4, as mm's but for `this`, which is `self`. func_809C59A4 is called here (0x3E86D8), so this isn't in
 * z_en_bom_bowl_man.cpp, whose copy is static.
 * MM3D's: CutsceneManager_Queue takes 1 (0x4908A4) and CutsceneManager_IsNext 0 (0x4907CC); unk_2C0 is cleared after
 * unk_2D4 and unk_290 are set (0x4907F8), where mm clears it first; unk_2BC is 15 (0x4908FC; mm 10: 20 to 30 frames a
 * second); the message window is closed with FUN_00606b1c(MessageMgr_Get()->window, 1) (0x4909C0, 0x490A9C) where mm
 * sets msgLength to 0; D_809C6100 and D_809C6104 are PlayState's; notebook events take a third argument, -1.
 * FUN_004d2818 is mm's func_809C51B4. mm's unused pad is left out. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

void func_809C4DA4(EnBomBowlMan* self, PlayState* play) {
    Math_SmoothStepToS(&self->unk_290, self->unk_2D4, 1, 0x1388, 0);

    if (self->unk_2B8 == 0) {
        Player* player = GET_PLAYER(play);

        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csIdList[2], 1);
            return;
        }

        if (!CutsceneManager_IsNext(self->csIdList[2], 0)) {
            CutsceneManager_Queue(self->csIdList[2], 1);
            return;
        }

        CutsceneManager_StartWithPlayerCs(self->csIdList[2], &self->actor);
        self->unk_2B8 = 1;
        self->unk_2D4 = self->actor.yawTowardsPlayer;
        self->unk_290 = self->actor.yawTowardsPlayer;
        self->unk_2C0 = 0;
        if (player->transformation == PLAYER_FORM_HUMAN) {
            Message_StartTextbox(play, D_809C618C[0], &self->actor);
        } else {
            Message_StartTextbox(play, D_809C6198[0], &self->actor);
        }
    }

    if ((self->unk_2BC == 0) && (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Player* player = GET_PLAYER(play);
        s32 sp28 = false;

        Message_CloseTextbox(play);

        switch (self->unk_2C0) {
            case 0:
                self->unk_2C0 = 1;
                play->D_809C6104 = 1;
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(self->csIdList[2])),
                                      &self->unk_2D8->actor);
                self->unk_2D4 = 0;
                self->unk_2BC = 15;
                EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_SALUTE, 1.0f);
                break;

            case 1:
                play->D_809C6104 = 0;
                EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
                self->unk_2D4 = self->actor.yawTowardsPlayer;
                self->unk_2C0 = 2;
                if ((player->transformation == PLAYER_FORM_HUMAN) && CHECK_QUEST_ITEM(QUEST_BOMBERS_NOTEBOOK)) {
                    self->unk_2C0 = 4;
                }
                break;

            case 2:
                if (player->transformation == PLAYER_FORM_HUMAN) {
                    self->unk_2B8 = 2;
                    CutsceneManager_Stop(self->csIdList[2]);
                    func_809C59A4(self, play);
                    sp28 = true;
                } else {
                    self->unk_2C0 = 3;
                    FUN_00606b1c(MessageMgr_Get()->window, 1);
                    EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_HANDS_ON_HIPS, 1.0f);
                    play->D_809C6100 = 1;
                    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
                        CutsceneManager_Queue(self->csIdList[3], 1);
                    } else if (!CutsceneManager_IsNext(self->csIdList[3], 0)) {
                        CutsceneManager_Queue(self->csIdList[3], 1);
                    }
                    CutsceneManager_Stop(self->csIdList[2]);
                    self->actionFunc = func_809C5B1C;
                    sp28 = true;
                }
                break;

            case 3:
                if (player->transformation == PLAYER_FORM_HUMAN) {
                    self->unk_2C0 = 4;
                } else {
                    self->actionFunc = FUN_004d2818;
                    return;
                }
                break;

            case 4:
                if (self->unk_2B8 != 2) {
                    CutsceneManager_Stop(self->csIdList[2]);
                }
                FUN_00606b1c(MessageMgr_Get()->window, 1);
                EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_HANDS_ON_HIPS, 1.0f);
                play->D_809C6100 = 1;
                self->actionFunc = func_809C5B1C;
                sp28 = true;
                break;

            case 5:
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_LEARNED_SECRET_CODE, -1);
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_BOMBERS_NOTEBOOK, -1);
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_BOMBERS, -1);
                self->actionFunc = FUN_004d2818;
                sp28 = true;
                break;

            default:
                break;
        }

        if (!sp28) {
            if (player->transformation == PLAYER_FORM_HUMAN) {
                Message_ContinueTextbox(play, D_809C618C[self->unk_2C0]);
            } else {
                Message_ContinueTextbox(play, D_809C6198[self->unk_2C0]);
            }
        }
    }
}
}
