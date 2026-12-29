/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ladder/z_bg_ladder.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the flags and draw writes through
 * thisx, size an s32, and MM3D's: BgLadder_Init makes
 * each size's model with func_003B9C2C(actor, play, size, 1) and takes its mesh from FUN_00334434(actor, play, size)
 * where mm's loads gWoodenLadder12RungCol and the others; FUN_004d66a0 and FUN_004e9810 are mm's
 * DynaPoly_DisableCollision and DynaPoly_EnableCollision; CutsceneManager_Queue and CutsceneManager_IsNext take MM3D's
 * second argument (1 and 0). BgLadder_Draw is in z_bg_ladder_2.cpp.
 * BgLadder_Init takes play as play2, with mm's usual alias for it (mm's own has none): play2 goes to every call that
 * takes play whole. Size is an s32 because a C++ conversion to mm's BgLadderSize reads params as a byte.
 * FUN_003c4424 (mm's BgLadder_Destroy) also frees MM3D's model (0x3C4440). */
#include "game/actors/Bg_Ladder/z_bg_ladder.h"

extern "C" {

void BgLadder_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    BgLadder* self = (BgLadder*)thisx;
    s32 size;

    Actor_ProcessInitChain(&self->dyna.actor, sBgLadderInitChain);

    self->switchFlag = BGLADDER_GET_SWITCH_FLAG(thisx);
    thisx->params = BGLADDER_GET_SIZE(thisx);
    DynaPolyActor_Init(&self->dyna, 0);
    size = thisx->params;

    if (size == LADDER_SIZE_12RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play2, LADDER_SIZE_12RUNG, 1);
        DynaPolyActor_LoadMesh(play2, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, LADDER_SIZE_12RUNG));
    } else if (size == LADDER_SIZE_16RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play2, LADDER_SIZE_16RUNG, 1);
        DynaPolyActor_LoadMesh(play2, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, LADDER_SIZE_16RUNG));
    } else if (size == LADDER_SIZE_20RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play2, LADDER_SIZE_20RUNG, 1);
        DynaPolyActor_LoadMesh(play2, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, LADDER_SIZE_20RUNG));
    } else if (size == LADDER_SIZE_24RUNG) {
        self->model = func_003B9C2C(&self->dyna.actor, play2, LADDER_SIZE_24RUNG, 1);
        DynaPolyActor_LoadMesh(play2, &self->dyna,
                               (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, LADDER_SIZE_24RUNG));
    } else {
        Actor_Kill(&self->dyna.actor);
        return;
    }

    if (Flags_GetSwitch(play2, self->switchFlag)) {
        // If the flag is set, then the ladder draws immediately
        self->alpha = 255;
        thisx->flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED; // always update = off
        self->action = BgLadder_DoNothing;
    } else {
        // Otherwise, the ladder doesn't draw; wait for the flag to be set
        self->alpha = 5;
        FUN_004d66a0(play2, &play->colCtx.dyna, self->dyna.bgId);
        thisx->draw = NULL;
        self->action = BgLadder_Wait;
    }
}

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

void FUN_003c4424(Actor* thisx, PlayState* play) {
    BgLadder* self = (BgLadder*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
