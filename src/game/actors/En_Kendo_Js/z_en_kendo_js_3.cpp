/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.c.
 * EnKendoJs_ExpertCourse, with RetractLogs and SetExpertCourseCamera inlined. Function bodies as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's timers are 210 and 180 (mm's 140 and 120), and the
 * 0x272E message also queues the bombers' notebook with the text id. */
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"
#include "game/actors/En_Maruta/z_en_maruta.h"

extern "C" {

static void EnKendoJs_Expert_RetractLogs(EnKendoJs* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (actor != NULL) {
        if (actor->id == ACTOR_EN_MARUTA) {
            ((EnMaruta*)actor)->isRetracting = true;
        }
        actor = actor->next;
    }
    self->numLogs = 0;
}

static void EnKendoJs_Expert_SetCamera(EnKendoJs* self, PlayState* play) {
    if (self->actor.csId != CS_ID_NONE) {
        Camera_ChangeActorCsCamIndex(play->cameraPtrs[CAM_ID_MAIN],
                                     CutsceneManager_GetCutsceneEntry(self->actor.csId)->csCamId);
    }
}

#ifdef NON_MATCHING
// 4 off, the game's length. The first (u8)Rand_Next() % 3 keeps the masked value in r1 and the quotient in r0;
// the game keeps the masked value in r0 and the quotient in r1. The second modulo matches.
void EnKendoJs_ExpertCourse(EnKendoJs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->timer >= 210) {
        if (self->expertRound == 5) {
            if (gCommonData.minigameScore == 30) {
                Message_StartTextbox(play, 0x272D, &self->actor);
                self->curTextId = 0x272D;
            } else {
                Message_StartTextbox(play, 0x272E, &self->actor);
                self->curTextId = 0x272E;
                Message_BombersNotebookQueueEvent(play, 0x11E, 0x272E);
            }
            player->stateFlags1 |= PLAYER_STATE1_20;
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_PLAYING_SWORDSMAN_MINIGAME);
            EnKendoJs_SetupMessageStateHandler(self, play);
            return;
        }

        Audio_PlaySfx(NA_SE_SY_FOUND);
        EnKendoJs_SpawnLog(self, play, ((u8)Rand_Next() % 3) + 1);
        EnKendoJs_SpawnLog(self, play, ((u8)Rand_Next() % 3) + 4);
        self->timer = 0;
        self->expertRound++;
    } else if (self->timer == 180) {
        EnKendoJs_Expert_RetractLogs(self, play);
        self->timer++;
    } else {
        self->timer++;
    }

    if (self->isSlashingLog == true) {
        if ((player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_START) ||
            (player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_FINISH)) {
            play->interfaceCtx.minigamePoints = 3;
            if (gCommonData.minigameScore >= 27) {
                player->stateFlags1 |= PLAYER_STATE1_20;
            }
        } else if (player->meleeWeaponAnimation == PLAYER_MWA_STAB_1H) {
            play->interfaceCtx.minigamePoints = 2;
        } else {
            play->interfaceCtx.minigamePoints = 1;
        }
        Actor_PlaySfx(&self->actor, NA_SE_SY_TRE_BOX_APPEAR);
        self->isSlashingLog = false;
    }
    EnKendoJs_Expert_SetCamera(self, play);
}
#endif
}
