/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_809C53A4 and
 * func_809C4B6C are static because MM3D inlines them. MM3D's CutsceneManager_Queue and CutsceneManager_IsNext take a
 * second argument (1 and 0), and func_809C5738 compares the squared distance to the next point with SQ(4.0f) where
 * mm compares its sqrtf with 4.0f.
 * func_809C5598, func_809C59F0 and func_809C5BF4 are mm's too; func_809C59A4Inline is z_en_bom_bowl_man_4.cpp's
 * func_809C59A4, static because MM3D inlines it. func_809C5BF4 reads the current frame through FUN_004d19ec, compares
 * unk_2F4 with D_809C6100 - 1 where mm compares D_809C6100 with unk_2F4 + 1, and tests D_809C6100 >= 6 where mm tests
 * > 5. mm's file-level D_809C6100 and D_809C6104 are PlayState's. func_809C5B1C inlines func_809C5BA0. func_809C5408
 * (NON_MATCHING) compares the squared distance with SQ(4.0f) where mm compares its sqrtf with 4.0f; func_809C5524 is
 * static (MM3D inlines it).
 */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

static void func_809C53A4(EnBomBowlMan* self) {
    self->actor.draw = EnBomBowlMan_Draw;
    self->actor.world.pos.x = 1360.0f;
    self->actor.world.pos.z = -1870.0f;
    EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_RUN, 1.0f);
    self->unk_29C = 3;
    self->actionFunc = func_809C5408;
}

#ifdef NON_MATCHING
// 8 words off: in the distance test armcc swaps the VFP registers of x - 1350.0f and z + 1800.0f.
static void func_809C5524(EnBomBowlMan* self, PlayState* play) {
    self->actor.textId = 0x730;
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) {
        self->actor.textId = 0x72F;
    }
    EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
    Message_StartTextbox(play, self->actor.textId, &self->actor);
    self->actionFunc = func_809C5598;
}

void func_809C5408(EnBomBowlMan* self, PlayState* play) {
    s32 pad[2];
    Player* player = GET_PLAYER(play);

    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &player->actor.world.pos), 1,
                       0x1388, 0);
    Math_SmoothStepToS(&player->actor.shape.rot.y, Math_Vec3f_Yaw(&player->actor.world.pos, &self->actor.world.pos), 1,
                       0x1388, 0);
    player->actor.world.rot.y = player->actor.shape.rot.y;
    Math_ApproachF(&self->actor.world.pos.x, 1350.0f, 0.3f, 2.0f);
    Math_ApproachF(&self->actor.world.pos.z, -1800.0f, 0.3f, 2.0f);
    if ((SQ(self->actor.world.pos.x - 1350.0f) + SQ(self->actor.world.pos.z + 1800.0f)) < SQ(4.0f)) {
        func_809C5524(self, play);
    }
}
#endif

void func_809C5310(EnBomBowlMan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->actor.world.pos.x < 1510.0f) {
        if (player->transformation != PLAYER_FORM_DEKU) {
            if (self->actor.xzDistToPlayer < self->unk_2C8) {
                Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
                func_809C53A4(self);
            }
        } else {
            Actor_Kill(&self->actor);
        }
    }
}

static void func_809C4B6C(EnBomBowlMan* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL)) {
        if (!SubS_CopyPointFromPath(self->path, self->unk_298, &self->unk_2A0)) {
            Actor_Kill(&self->actor);
        }
    }
}

void func_809C5738(EnBomBowlMan* self, PlayState* play) {
    s32 pad[3];
    s16 yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_2A0);

    if (self->unk_2C2 == 0) {
        if ((play->msgCtx.bombersNotebookEventQueueCount == 0) &&
            ((play->msgCtx.msgMode == MSGMODE_NONE) || (Message_GetState(&play->msgCtx) == TEXT_STATE_DONE))) {
            self->unk_2C2 = 1;
            func_809C4B6C(self);
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
                CutsceneManager_Queue(self->csId, 1);
            } else if (!CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_Queue(self->csId, 1);
            } else {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
                self->unk_2C2 = 2;
                EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_RUN, 1.0f);
            }
        }
    } else if (self->unk_2C2 == 1) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csId, 1);
        } else if (!CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_Queue(self->csId, 1);
        } else {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
            self->unk_2C2 = 2;
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_RUN, 1.0f);
        }
    } else {
        Math_SmoothStepToS(&self->actor.world.rot.y, yaw, 1, 0x7D0, 0xA);
        Math_ApproachF(&self->actor.world.pos.x, self->unk_2A0.x, 0.5f, 6.0f);
        Math_ApproachF(&self->actor.world.pos.z, self->unk_2A0.z, 0.5f, 6.0f);
        if (((SQ(self->actor.world.pos.x - self->unk_2A0.x) + SQ(self->actor.world.pos.z - self->unk_2A0.z)) <
             SQ(4.0f)) &&
            (self->path != NULL)) {
            self->unk_298++;
            if (self->unk_298 >= self->path->count) {
                SET_WEEKEVENTREG(WEEKEVENTREG_84_80);
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_83_04);
                CutsceneManager_Stop(self->csId);
                Actor_Kill(&self->actor);
                return;
            }

            func_809C4B6C(self);
        }
    }
}

static void func_809C59A4Inline(EnBomBowlMan* self, PlayState* play) {
    Actor_OfferGetItem(&self->actor, play, GI_BOMBERS_NOTEBOOK, 300.0f, 300.0f);
    self->unk_29C = 1;
    self->actionFunc = func_809C59F0;
}

void func_809C5598(EnBomBowlMan* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if ((self->actor.textId == 0x72F) || (self->actor.textId == 0x730)) {
            self->actor.textId = 0x731;
        } else if (self->actor.textId == 0x731) {
            self->actor.textId = 0x732;
        } else if (self->actor.textId == 0x732) {
            self->actor.textId = 0x733;
        } else if (self->actor.textId == 0x733) {
            self->actor.textId = 0x734;
        } else if (self->actor.textId == 0x734) {
            self->actor.textId = 0x715;
        } else if (self->actor.textId == 0x715) {
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_END);
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_SALUTE, 1.0f);
            func_809C59A4Inline(self, play);
            return;
        } else if (self->actor.textId == 0x716) {
            self->actor.textId = 0x735;
        } else if (self->actor.textId == 0x735) {
            self->unk_2C2 = 0;
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_SALUTE, 1.0f);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_LEARNED_SECRET_CODE, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_BOMBERS_NOTEBOOK, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_BOMBERS, -1);
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
            self->actionFunc = func_809C5738;
            return;
        }
        Message_ContinueTextbox(play, self->actor.textId);
    }
}

void func_809C59F0(EnBomBowlMan* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        if (self->unk_2F6 == ENBOMBOWLMAN_F0_0) {
            self->unk_2C0 = 3;
            self->actor.textId = D_809C618C[self->unk_2C0];
        } else {
            self->actor.textId = 0x716;
        }
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
        self->actionFunc = func_809C5AA4;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_BOMBERS_NOTEBOOK, 300.0f, 300.0f);
    }
}

void func_809C5BF4(EnBomBowlMan* self, PlayState* play) {
    f32 curFrame = FUN_004d19ec(&self->skelAnime);
    Camera* subCam;

    if ((play->D_809C6104 != 0) && (self->animIndex != ENBOMBOWLMAN_ANIM_JUMP)) {
        EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_JUMP, 1.0f);
    }

    if ((self->animIndex == ENBOMBOWLMAN_ANIM_JUMP) && (curFrame >= self->animEndFrame)) {
        EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_IDLE, 1.0f);
    }

    if (play->D_809C6100 != 0) {
        if ((self->animIndex == ENBOMBOWLMAN_ANIM_IDLE) && (self->unk_2F4 == (play->D_809C6100 - 1))) {
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_TURN_AROUND, 1.0f);
        }

        if ((self->animIndex == ENBOMBOWLMAN_ANIM_TURN_AROUND) && (curFrame >= self->animEndFrame)) {
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_SHOW_NUMBER, 1.0f);
            play->D_809C6100++;
        }

        if (self->unk_2F4 == 0) {
            subCam = Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(self->csIdList[3]));

            if (play->D_809C6100 >= 6) {
                Player* player = GET_PLAYER(play);

                Message_CloseTextbox(play);
                Camera_SetTargetActor(subCam, &self->unk_2D8->actor);
                EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_TALK_SHOWING_NUMBER, 1.0f);
                play->D_809C6100 = 0;
                if (player->transformation == PLAYER_FORM_HUMAN) {
                    self->unk_2C0 = 5;
                    Message_StartTextbox(play, D_809C618C[self->unk_2C0], &self->actor);
                } else {
                    self->unk_2C0 = 3;
                    Message_StartTextbox(play, D_809C6198[self->unk_2C0], &self->actor);
                }
                self->unk_29C = 0;
                self->actionFunc = func_809C4DA4;
            } else {
                s32 idx = play->D_809C6100 - 1;

                Camera_SetTargetActor(subCam, &self->unk_2DC[idx]->actor);
            }
        }
    }
}

void func_809C5B1C(EnBomBowlMan* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->csIdList[3], 1);
    } else if (!CutsceneManager_IsNext(self->csIdList[3], 0)) {
        CutsceneManager_Queue(self->csIdList[3], 1);
    } else {
        CutsceneManager_StartWithPlayerCs(self->csIdList[3], &self->actor);
        if (self->unk_2F4 != 0) {
            EnBomBowlMan_ChangeAnim(self, ENBOMBOWLMAN_ANIM_IDLE, 1.0f);
        } else {
            self->animIndex = ENBOMBOWLMAN_ANIM_IDLE;
        }
        self->unk_29C = 2;
        self->actionFunc = func_809C5BF4;
    }
}
}
