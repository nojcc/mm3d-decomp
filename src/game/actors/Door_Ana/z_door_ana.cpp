/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Ana/z_door_ana.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). DoorAna_SetupAction is static: MM3D
 * inlines it. DoorAna_WaitOpen: MM3D copies all of world.pos into the grotto respawn (mm sets only pos.y), through
 * core registers (three CopyF32), and Play_SetupRespawnPoint is 0x226C98.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * DoorAna_Init: MM3D also loads an object's file for the hidden grottos (0x38DB60) and the model (0x38DB04), and sets
 * bit 3 of actor.unk_020[0] (0x38DB1C). */
#include "game/actors/Door_Ana/z_door_ana.h"

extern "C" {

void DoorAna_GrabLink(DoorAna* self, PlayState* play) {
    Player* player;
    s8 pad[2];

    if (CutsceneManager_GetCurrentCsId() != self->actor.csId) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }

    if ((self->actor.playerHeightRel <= 0.0f) && (self->actor.xzDistToPlayer > 20.0f)) {
        player = GET_PLAYER(play);
        player->actor.world.pos.x = self->actor.world.pos.x + Math_SinS(self->actor.yawTowardsPlayer) * 20.0f;
        player->actor.world.pos.z = self->actor.world.pos.z + Math_CosS(self->actor.yawTowardsPlayer) * 20.0f;
    }
}
static void DoorAna_SetupAction(DoorAna* self, DoorAnaActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void DoorAna_WaitClosed(DoorAna* self, PlayState* play) {
    s32 grottoIsOpen = false;
    u32 grottoType = DOORANA_GET_TYPE(&self->actor);

    if (grottoType == DOORANA_TYPE_HIDDEN_STORMS) {
        //! @bug Implementation from OoT is not updated for MM, grotto does not open on Song of Storms
        if (self->actor.xyzDistToPlayerSq < SQ(200.0f) && CutsceneFlags_Get(play, 5)) {
            grottoIsOpen = true;
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update OFF
        }

    } else {
        if (self->bombCollider.base.acFlags & AC_HIT) { // bomb collision
            grottoIsOpen = true;
            Collider_DestroyCylinder(play, &self->bombCollider);

        } else {
            Collider_UpdateCylinder(&self->actor, &self->bombCollider);
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->bombCollider.base);
        }
    }

    if (grottoIsOpen) {
        DOORANA_SET_TYPE(&self->actor, DOORANA_TYPE_VISIBLE);
        DoorAna_SetupAction(self, DoorAna_WaitOpen);
        Audio_PlaySfx(NA_SE_SY_CORRECT_CHIME);
    }

    Actor_SetClosestSecretDistance(&self->actor, play);
}

#ifdef NON_MATCHING
// 27 words off: the game addresses respawn[RESPAWN_MODE_UNK_3] from gCommonData + 0x13400 (pos at +0x288, yaw through
// a second base at +0x200), where armcc anchors at gCommonData + 0x13600; the registers in the else branch follow.
void DoorAna_WaitOpen(DoorAna* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 grottoType = DOORANA_GET_TYPE(&self->actor);

    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.001f)) {
        if ((self->actor.attentionRangeType != ATTENTION_RANGE_0) && (play->transitionTrigger == TRANS_TRIGGER_OFF) &&
            (play->transitionMode == TRANS_MODE_OFF) && (player->stateFlags1 & PLAYER_STATE1_80000000) &&
            (player->av1.actionVar1 == 0)) {

            if (grottoType == DOORANA_TYPE_VISIBLE_SCENE_EXIT) {
                s32 exitIndex = DOORANA_GET_EXIT_INDEX(&self->actor);

                play->nextEntrance = play->setupExitList[exitIndex];
            } else {
                s32 destinationIdx = DOORANA_GET_ENTRANCE(&self->actor);

                Play_SetupRespawnPoint(play, RESPAWN_MODE_UNK_3, PLAYER_PARAMS(0xFF, PLAYER_START_MODE_GROTTO));

                CopyF32(&gCommonData.respawn[RESPAWN_MODE_UNK_3].pos[0], &self->actor.world.pos.x);
                CopyF32(&gCommonData.respawn[RESPAWN_MODE_UNK_3].pos[1], &self->actor.world.pos.y);
                CopyF32(&gCommonData.respawn[RESPAWN_MODE_UNK_3].pos[2], &self->actor.world.pos.z);
                gCommonData.respawn[RESPAWN_MODE_UNK_3].yaw = self->actor.home.rot.y;

                // Stores item and chest flag that ACTOR_EN_TORCH uses for spawning the grotto chest
                gCommonData.respawn[RESPAWN_MODE_UNK_3].data = DOORANA_GET_ITEMFLAGS(&self->actor);

                if (destinationIdx < 0) {
                    destinationIdx = DOORANA_GET_EX_ENTRANCE(&self->actor);
                }

                play->nextEntrance = sDoorAnaEntrances[destinationIdx];
            }

            DoorAna_SetupAction(self, DoorAna_GrabLink);

        } else if (!Play_InCsMode(play) && !(player->stateFlags1 & (PLAYER_STATE1_8000000 | PLAYER_STATE1_800000)) &&
                   (self->actor.xzDistToPlayer <= 20.0f) && (self->actor.playerHeightRel >= -50.0f) &&
                   (self->actor.playerHeightRel <= 15.0f)) {
            player->stateFlags1 |= PLAYER_STATE1_80000000;
            self->actor.attentionRangeType = ATTENTION_RANGE_1;

        } else {
            self->actor.attentionRangeType = ATTENTION_RANGE_0;
        }
    }

    Actor_SetScale(&self->actor, self->actor.scale.x);
}
#endif

void DoorAna_Init(Actor* thisx, PlayState* play) {
    DoorAna* self = (DoorAna*)thisx;
    s32 grottoType = DOORANA_GET_TYPE(&self->actor);

    self->actor.shape.rot.y = self->actor.shape.rot.z = 0;

    if (grottoType == DOORANA_TYPE_HIDDEN_STORMS || grottoType == DOORANA_TYPE_HIDDEN_BOMB) {
        if (grottoType == DOORANA_TYPE_HIDDEN_BOMB) {
            Collider_InitAndSetCylinder(play, &self->bombCollider, thisx, &sDoorAnaCylinderInit);
        } else {
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update
        }

        Actor_SetScale(thisx, 0);
        DoorAna_SetupAction(self, DoorAna_WaitClosed);
        FUN_005ef200(&self->unk_258, 1, 0, play);
    } else {
        DoorAna_SetupAction(self, DoorAna_WaitOpen);
    }

    FUN_001f4fec(thisx, play, &self->model, 0, 0);
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    self->actor.unk_020[0] |= 8;
}
}
