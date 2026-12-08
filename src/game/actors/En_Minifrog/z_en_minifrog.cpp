/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's EnMinifrog_EndChoir: its EnMinifrog_TurnToPlayer, static because MM3D inlines it,
 * takes play and turns only while flags' 0x400 is clear or the player has no csAction (mm's always turns), and once
 * the talk is accepted it queues Bombers' Notebook events 190 and 191.
 * EnMinifrog_SetupNextFrogInit and EnMinifrog_BeginChoirCutscene: where mm calls EnMinifrog_SetJumpState, MM3D's
 * EnMinifrog_SetChoirJumpState (static, inlined) plays animation 1 (FROG_ANIM_1) once from the ground state 2 with
 * morphFrames -4.0f and sets jumpState 3, a state mm lacks. EnMinifrog_BeginChoirCutscene first does that and goes on
 * only while jumpState is 3. Its cutscene calls take MM3D's second arguments (CutsceneManager_IsNext's 0,
 * CutsceneManager_Queue's 1); mm's Audio_PlaySequenceAtDefaultPos(SEQ_PLAYER_BGM_SUB, NA_BGM_FROG_SONG) is
 * FUN_0032d7dc(), and setPlayerTalkAnim takes the animation's index (0x210, mm's gPlayerAnim_pn_gakkiplay).
 * EnMinifrog_SetupNextFrogInit's EnMinifrog_TurnToPlayer is the file's MM3D one (with play).
 */
#include "game/actors/En_Minifrog/z_en_minifrog.h"

extern "C" {

void EnMinifrog_UpdateMissingFrog(Actor* thisx, PlayState* play) {
    EnMinifrog* self = (EnMinifrog*)thisx;
    EnMinifrog* missingFrog;

    missingFrog = self->frog;
    if ((missingFrog != NULL) && (missingFrog->actor.home.rot.z == (self->actor.params & 0xF))) {
        missingFrog->frog = self;
    }
}

static void EnMinifrog_TurnToPlayer(EnMinifrog* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(self->flags & 0x400) || (player->csAction == 0)) {
        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x400);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
}

void EnMinifrog_EndChoir(EnMinifrog* self, PlayState* play) {
    EnMinifrog_TurnToPlayer(self, play);
    EnMinifrog_Jump(self);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0xD7E, &self->actor);
        self->actionFunc = EnMinifrog_YellowFrogDialog;
        Message_BombersNotebookQueueEvent(play, 190, -1);
        Message_BombersNotebookQueueEvent(play, 191, -1);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

static void EnMinifrog_TurnToMissingFrog(EnMinifrog* self) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 0x400);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

static void EnMinifrog_SetChoirJumpState(EnMinifrog* self) {
    if (self->jumpState == 2) {
        FUN_0046bf8c(&self->skelAnime, FROG_ANIM_1, 1.0f, 0.0f, FUN_00224424(&self->skelAnime, FROG_ANIM_1),
                     ANIMMODE_ONCE, -4.0f);
        self->jumpState = 3;
    }
}

void EnMinifrog_SetupNextFrogInit(EnMinifrog* self, PlayState* play) {
    EnMinifrog* nextFrog;
    EnMinifrog* missingFrog;

    EnMinifrog_Jump(self);
    nextFrog = self->frog;
    if (nextFrog != NULL) {
        missingFrog = nextFrog->frog;
        if (nextFrog->frog != NULL) {
            // Set home to missing frog
            self->actor.home.rot.y = Actor_WorldYawTowardActor(&self->actor, &missingFrog->actor);
            EnMinifrog_TurnToMissingFrog(self);
        } else {
            EnMinifrog_TurnToPlayer(self, play);
        }

        if (self->frog->actor.home.rot.z == (self->actor.params & 0xF)) {
            EnMinifrog_SetChoirJumpState(self);
            self->frog->actor.home.rot.z = 0;
        }
    }
}

void EnMinifrog_BeginChoirCutscene(EnMinifrog* self, PlayState* play) {
    EnMinifrog_Jump(self);
    EnMinifrog_SetChoirJumpState(self);
    if (self->jumpState != 3) {
        return;
    }

    if (self->actor.csId == CS_ID_NONE) {
        self->actionFunc = EnMinifrog_SetupNextFrogChoir;
    } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        self->actionFunc = EnMinifrog_SetupNextFrogChoir;
        self->timer = 5;
        FUN_0032d7dc();
        self->flags |= 0x100;
        play->setPlayerTalkAnim(play, 0x210, ANIMMODE_LOOP);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
