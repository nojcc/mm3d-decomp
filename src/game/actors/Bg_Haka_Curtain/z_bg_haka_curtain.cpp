/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Haka_Curtain/z_bg_haka_curtain.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d; func_80B6DCEC is static here because MM3D inlines it.
 * BgHakaCurtain_Init makes its model with func_003B9C2C and its collision with FUN_00334434 index 2.
 * When the room is clear it sets the action to FUN_00583480 and world.pos.y to home.pos.y + 150
 * (mm: func_80B6DE80, and no y change); otherwise the action is func_80B6DCAC.
 * BgHakaCurtain_Update is NON_MATCHING: it inlines func_80B6DD80, and the game stores velocity.y
 * before the action while armcc stores the action first either way. */
#include "game/actors/Bg_Haka_Curtain/z_bg_haka_curtain.h"

extern "C" {

extern InitChainEntry sBgHakaCurtainInitChain[];

void BgHakaCurtain_Init(Actor* thisx, PlayState* play) {
    BgHakaCurtain* self = (BgHakaCurtain*)thisx;

    Actor_ProcessInitChain(&self->dyna.actor, sBgHakaCurtainInitChain);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    self->model = func_003B9C2C(&self->dyna.actor, play, 4, 1);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 2));
    if (Flags_GetClear(play, self->dyna.actor.room) == 0) {
        self->actionFunc = func_80B6DCAC;
    } else {
        self->actionFunc = FUN_00583480;
        self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 150.0f;
    }
}

static void func_80B6DCEC(BgHakaCurtain* self) {
    self->actionFunc = FUN_00340c0c;
}

void func_80B6DCAC(BgHakaCurtain* self, PlayState* play) {
    if (Flags_GetClear(play, self->dyna.actor.room)) {
        func_80B6DCEC(self);
    }
}

#ifdef NON_MATCHING
// The game stores velocity.y and then the action. armcc stores the action first, in either source order.
void BgHakaCurtain_Update(Actor* thisx, PlayState* play) {
    BgHakaCurtain* self = (BgHakaCurtain*)thisx;
    CsCmdActorCue* cue;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_469)) {
        cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_469)];
        if ((play->csCtx.curFrame == cue->startFrame) && (cue->id == 2)) {
            self->actionFunc = func_80B6DD9C;
            self->dyna.actor.velocity.y = 0.0f;
        }
    }
    self->actionFunc(self, play);
}
#endif

// 0x4D4B74, mm's BgHakaCurtain_Draw by the draw slot of the actor's profile (0x65CEFC): draws the model with a
// copy of the actor's matrix.
void FUN_004d4b74(Actor* thisx, PlayState* play) {
    BgHakaCurtain* self = (BgHakaCurtain*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
