/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ladder/z_bg_ladder.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the flags and draw writes through
 * thisx, size an s32, and MM3D's: BgLadder_Init makes
 * each size's model with func_003B9C2C(actor, play, size, 1) and takes its mesh from FUN_00334434(actor, play, size)
 * where mm's loads gWoodenLadder12RungCol and the others; FUN_004d66a0 and FUN_004e9810 are mm's
 * DynaPoly_DisableCollision and DynaPoly_EnableCollision; CutsceneManager_Queue and CutsceneManager_IsNext take MM3D's
 * second argument (1 and 0). BgLadder_Draw is not ported.
 */
#include "game/actors/Bg_Ladder/z_bg_ladder.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game sets up FUN_004d66a0's play argument (mov r0) before &play->colCtx.dyna (add r1); armcc
// sets r1 first. Size is an s32 (mm's BgLadderSize: a C++ enum conversion reads params with ldrb).
void BgLadder_Init(Actor* thisx, PlayState* play) {
    BgLadder* self = (BgLadder*)thisx;
    s32 size;

    Actor_ProcessInitChain(&self->dyna.actor, sBgLadderInitChain);

    self->switchFlag = BGLADDER_GET_SWITCH_FLAG(thisx);
    thisx->params = BGLADDER_GET_SIZE(thisx);
    DynaPolyActor_Init(&self->dyna, 0);
    size = thisx->params;

    if (size == LADDER_SIZE_12RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play, LADDER_SIZE_12RUNG, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, LADDER_SIZE_12RUNG));
    } else if (size == LADDER_SIZE_16RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play, LADDER_SIZE_16RUNG, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, LADDER_SIZE_16RUNG));
    } else if (size == LADDER_SIZE_20RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play, LADDER_SIZE_20RUNG, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, LADDER_SIZE_20RUNG));
    } else if (size == LADDER_SIZE_24RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play, LADDER_SIZE_24RUNG, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, LADDER_SIZE_24RUNG));
    } else {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    if (Flags_GetSwitch(play, self->switchFlag)) {
        // If the flag is set, then the ladder draws immediately
        self->alpha = 255;
        thisx->flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update = off
        self->action = BgLadder_DoNothing;
    } else {
        // Otherwise, the ladder doesn't draw; wait for the flag to be set
        self->alpha = 5;
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
        thisx->draw = NULL;
        self->action = BgLadder_Wait;
    }
}
#endif

void BgLadder_Wait(BgLadder* self, PlayState* play) {
    // Wait for the flag to be set, then trigger the cutscene
    if (Flags_GetSwitch(play, self->switchFlag)) {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->action = BgLadder_StartCutscene;
    }
}

void BgLadder_StartCutscene(BgLadder* self, PlayState* play) {
    // Trigger the cutscene, then make the ladder fade in
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->dyna.actor.draw = BgLadder_Draw;
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_SECRET_LADDER_APPEAR);
        self->action = BgLadder_FadeIn;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

void BgLadder_FadeIn(BgLadder* self, PlayState* play) {
    // Fade in the ladder, then stop the cutscene & go idle
    self->alpha += 5;
    if (self->alpha >= 255) {
        self->alpha = 255;
        CutsceneManager_Stop(self->dyna.actor.csId);
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update = off
        self->action = BgLadder_DoNothing;
    }
}
}
