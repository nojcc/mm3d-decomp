/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_809C53A4 and
 * func_809C4B6C are static because MM3D inlines them. MM3D's CutsceneManager_Queue and CutsceneManager_IsNext take a
 * second argument (1 and 0), and func_809C5738 compares the squared distance to the next point with SQ(4.0f) where
 * mm compares its sqrtf with 4.0f. */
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
}
