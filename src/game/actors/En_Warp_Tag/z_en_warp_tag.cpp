/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1), mm's CLAMP_MIN(distance, 0.0f) is
 * written as an if, the respawn block's locals are declared in the block, and gCommonData.entrance and the player
 * params are passed straight to Play_SetRespawnData. EnWarpTag_GrottoReturn has the same two arguments, waits until
 * grottoExitDelay reaches 15 (mm's 10, scaled for 30 fps), plays no NA_SE_OC_SECRET_HOLE_OUT, mutes with
 * FUN_001ea718(8) where mm calls Audio_MuteAllSeqExceptSystemAndOcarina(5), and sets the word-sized seqId and
 * ambienceId to 0xFF. EnWarptag_Init reads params once; the flag clear and the WaitForPlayer
 * pointer land in the other order, and the object slot stays in r0. EnWarpTag_Unused809C0A20 compares
 * ocarinaMode as > OCARINA_MODE_ACTIVE (mm's >= OCARINA_MODE_WARP) and calls FUN_001d8a2c(0) before the other action.
 */
#include "game/actors/En_Warp_Tag/z_en_warp_tag.h"

extern "C" {

s32 Actor_OcarinaInteractionAccepted(Actor* actor, GameState* gameState);            // 0x3F0924
s32 Actor_OfferOcarinaInteractionNearby(Actor* actor, PlayState* play, f32 xzRange); // 0x47281C
extern u8 D_809C1000[];                                                              // 0x00686E40

#define OCARINA_MODE_ACTIVE 0x01
#define OCARINA_MODE_PLAYED_STORMS 0x09

void EnWarpTag_Unused809C0A20(EnWarptag* self, PlayState* play) {
    if (play->msgCtx.ocarinaMode == OCARINA_MODE_PLAYED_STORMS) {
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_WAIT);
        self->actionFunc = EnWarpTag_RespawnPlayer;
        CutsceneManager_Stop(CutsceneManager_GetCurrentCsId());
    } else if (play->msgCtx.ocarinaMode > OCARINA_MODE_ACTIVE) {
        play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        FUN_001d8a2c(0);
        self->actionFunc = EnWarpTag_Unused809C09A0;
    }
}

void EnWarpTag_Unused809C09A0(EnWarptag* self, PlayState* play) {
    if (Actor_OcarinaInteractionAccepted(&self->dyna.actor, &play->state)) {
        Message_DisplayOcarinaStaff(play, D_809C1000[WARPTAG_GET_3C0(&self->dyna.actor)]);
        self->actionFunc = EnWarpTag_Unused809C0A20;
    } else {
        Actor_OfferOcarinaInteractionNearby(&self->dyna.actor, play, 50.0f);
    }
}

#ifdef NON_MATCHING
// 7 words off, same size. The flag clear uses r0 and the WaitForPlayer pointer is loaded after it; the game loads
// that pointer into r0 first and clears the flag in r1. The object slot stays in r0; the game sign-extends it into
// r1 and points r0 at this before the store. params is one load: the two mm macros each read it.
void EnWarptag_Init(Actor* thisx, PlayState* play) {
    EnWarptag* self = (EnWarptag*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sEnWarptagInitChain);
    Actor_SetFocus(&self->dyna.actor, 0.0f);

    s16 params = self->dyna.actor.params;

    if ((params & 0x3C0) == WARPTAG_3C0_MAX) {
        self->dyna.actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;

        if (params < 0) {
            self->actionFunc = EnWarpTag_WaitForPlayer;
        } else {
            s8 slot = Object_GetSlot(&play->objectCtx, GAMEPLAY_DANGEON_KEEP);

            self->dangeonKeepObjectSlot = slot;
            if (slot < 0) {
                Actor_Kill(&self->dyna.actor);
            }

            self->actionFunc = EnWarpTag_CheckDungeonKeepObject;
        }
    } else {
        self->actionFunc = EnWarpTag_Unused809C09A0;
    }
}
#endif

void EnWarpTag_RespawnPlayer(EnWarptag* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 new15E;

    if ((play->playerCsIds[PLAYER_CS_ID_WARP_PAD_MOON] >= 0) &&
        (CutsceneManager_GetCurrentCsId() != play->playerCsIds[PLAYER_CS_ID_WARP_PAD_MOON])) {
        if (!CutsceneManager_IsNext(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_MOON], 0)) {
            CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_MOON], 1);

        } else {
            CutsceneManager_StartWithPlayerCs(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_MOON], &self->dyna.actor);
            Player_PlaySfx(player, NA_SE_PL_WARP_PLATE);
            Play_EnableMotionBlur(0);
        }

    } else {
        f32 diffX = player->actor.world.pos.x - self->dyna.actor.world.pos.x;
        f32 diffZ = player->actor.world.pos.z - self->dyna.actor.world.pos.z;
        f32 distance = sqrtf(SQ(diffX) + SQ(diffZ));

        if (distance != 0.0f) {
            distance = (distance - 1.0f) / distance;
            if (distance < 0.0f) {
                distance = 0.0f;
            }
        }

        player->actor.world.pos.x = self->dyna.actor.world.pos.x + (diffX * distance);
        player->actor.world.pos.z = self->dyna.actor.world.pos.z + (diffZ * distance);

        if (Math_StepToS(&self->unkValue15E, 0x2710, 0xC8)) {
            player->stateFlags3 |= 1;
            player->actor.gravity = -0.5f;

            if (self->dyna.actor.playerHeightRel < -80.0f) {
                ActorEntry* playerActorEntry;
                s32 playerSpawnIndex;
                u32 playerSpawnIndexPerForm[5];
                u8 playerForm;
                Vec3f newRespawnPos;

                playerSpawnIndexPerForm[0] = self->dyna.actor.params & 0x3F;
                playerSpawnIndexPerForm[4] = playerSpawnIndexPerForm[0];
                playerSpawnIndexPerForm[1] = self->dyna.actor.world.rot.x;
                playerSpawnIndexPerForm[2] = self->dyna.actor.world.rot.y;
                playerSpawnIndexPerForm[3] = self->dyna.actor.world.rot.z;

                if (self->dyna.actor.draw != NULL) {
                    playerForm = 0;
                } else {
                    playerForm = player->transformation;
                }

                playerSpawnIndex = playerSpawnIndexPerForm[playerForm];
                playerActorEntry = &play->linkActorEntry[playerSpawnIndex];
                newRespawnPos.x = playerActorEntry->pos.x;
                newRespawnPos.y = playerActorEntry->pos.y;
                newRespawnPos.z = playerActorEntry->pos.z;

                Play_SetRespawnData(play, 0, gCommonData.entrance, play->setupEntranceList[playerSpawnIndex].room,
                                    ((self->dyna.actor.params & 0x3C0) == 0x3C0) ? 0x9FF : 0x8FF, &newRespawnPos,
                                    DEG_TO_BINANG_ALT((playerActorEntry->rot.y >> 7) & 0x1FF));

                func_80169EFC(play);
                gCommonData.respawnFlag = -5;
                Play_DisableMotionBlur();
            }
        }

        player->actor.shape.rot.y += self->unkValue15E;
        new15E = self->unkValue15E - 0xFA0;
        if (new15E < 0) {
            new15E = 0;
        }
        Play_SetMotionBlurAlpha(new15E * (1 / 25.0f));
    }
}

void EnWarpTag_GrottoReturn(EnWarptag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() != self->dyna.actor.csId) {
        if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        } else {
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
        }
    }

    if (self->grottoExitDelay++ == 15) {
        play->nextEntrance = play->setupExitList[WARPTAG_GET_EXIT_INDEX(&self->dyna.actor)];
        Scene_SetExitFade(play);
        play->transitionTrigger = TRANS_TRIGGER_START;
        FUN_001ea718(8);
        gCommonData.seqId = 0xFF;
        gCommonData.ambienceId = 0xFF;
    }
}
}
