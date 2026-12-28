/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Tobira01/z_bg_tobira01.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: CutsceneManager_IsNext
 * and CutsceneManager_Queue take a second argument (0 and 1), posYTick runs to 90 (mm's 60) in steps of 10/9 (mm's
 * 5/3, the same height at 30 frames a second), and the timer is 270 (mm's 180).
 * FUN_0041b624 (mm's BgTobira01_Destroy) also frees MM3D's model (0x41B640). */
#include "game/actors/Bg_Tobira01/z_bg_tobira01.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off, from one instruction: the game multiplies posYTick by 10/9 and adds home.pos.y in two instructions
// (vmul, vadd), armcc in one (vmla); the branches after it shift by a word. Operand orders and casts tried.
void BgTobira01_Action(BgTobira01* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 csId = self->dyna.actor.csId;
    s16 prevPosYTick;

    if (self->cutsceneRequested) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        } else if (CutsceneManager_IsNext(csId, 0)) {
            CutsceneManager_StartWithPlayerCs(csId, &self->dyna.actor);
            SET_WEEKEVENTREG(WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE);
            self->cutsceneRequested = false;
        } else {
            CutsceneManager_Queue(csId, 1);
        }
    } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE) && (self->posYTick == 0) &&
               (play->actorCtx.playerImpact.timer != 0) &&
               (play->actorCtx.playerImpact.type == PLAYER_IMPACT_GORON_GROUND_POUND) &&
               (SurfaceType_GetSceneExitIndex(&play->colCtx, player->actor.floorPoly, player->actor.floorBgId) == 6)) {
        self->cutsceneRequested = true;
        self->unk16C = 0;
    }

    prevPosYTick = self->posYTick;
    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE)) {
        self->posYTick++;
    } else {
        self->posYTick--;
    }

    self->posYTick = CLAMP(self->posYTick, 0, 90);
    if (prevPosYTick != self->posYTick) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_STONEDOOR_OPEN_S);
        self->dyna.actor.world.pos.y = self->posY = (self->posYTick * (10.0f / 9.0f)) + self->dyna.actor.home.pos.y;
        self->timer = 270;
    }

    if (!(player->stateFlags1 & PLAYER_STATE1_TALKING) &&
        CHECK_WEEKEVENTREG(WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE) && (DECR(self->timer) == 0)) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_GATEKEEPER_OPENED_GORON_SHRINE);
    }
}
#endif

void FUN_0041b624(Actor* thisx, PlayState* play) {
    BgTobira01* self = (BgTobira01*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
