/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Shutter/z_bg_ikana_shutter.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument
 * MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h); func_80BD58F0 and
 * func_80BD5BC4 are static here because MM3D inlines them, as is func_80BD5B44 into func_80BD5B04.
 * func_80BD5A18 calls func_80BD5828 out of line. func_80BD5910 inlines func_80BD599C and, until the
 * shutter arrives, plays NA_SE_EV_WALL_SLIDE; the N64 game is silent there.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Ikana_Shutter/z_bg_ikana_shutter.h"
#include "z3Dquake.h"

extern "C" {

// Not in the header: z_bg_ikana_shutter_2.cpp has a static copy, which BgIkanaShutter_Init inlines.
void func_80BD5828(BgIkanaShutter* self); // 0x3EB3E4

static void BgIkanaShutter_SetupDoNothing(BgIkanaShutter* self) {
    self->actionFunc = BgIkanaShutter_DoNothing;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + -220.0f;
}

void func_80BD5BD8(BgIkanaShutter* self, PlayState* play) {
    Math_StepToF(&self->dyna.actor.velocity.y, 4.0f, 0.5f);
    if (Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + -220.0f, 0.5f,
                           self->dyna.actor.velocity.y, 1.0f) < 0.5f) {
        BgIkanaShutter_SetupDoNothing(self);
    }
}

static void func_80BD58F0(BgIkanaShutter* self) {
    self->dyna.actor.velocity.y = 0.6f;
    self->actionFunc = func_80BD5910;
}

static void func_80BD599C(BgIkanaShutter* self) {
    self->actionFunc = func_80BD59C4;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + 220.0f;
}

void func_80BD5910(BgIkanaShutter* self, PlayState* play) {
    Math_StepToF(&self->dyna.actor.velocity.y, 4.0f, 0.5f);
    if (Math_SmoothStepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y + 220.0f, 0.5f,
                           self->dyna.actor.velocity.y, 1.0f) < 0.5f) {
        func_80BD599C(self);
    } else {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_WALL_SLIDE);
    }
}

void func_80BD5894(BgIkanaShutter* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        func_80BD58F0(self);
        return;
    }
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
}

static void func_80BD5BC4(BgIkanaShutter* self) {
    self->actionFunc = func_80BD5BD8;
}

static void func_80BD5B44(BgIkanaShutter* self) {
    self->actionFunc = func_80BD5B60;
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
}

void func_80BD5B04(BgIkanaShutter* self, PlayState* play) {
    if (FUN_00503ab4(play, self->dyna.actor.room)) {
        func_80BD5B44(self);
    }
}

void func_80BD5B60(BgIkanaShutter* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        Flags_SetClear(play, self->dyna.actor.room);
        func_80BD5BC4(self);
        return;
    }
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
}

void func_80BD5A18(BgIkanaShutter* self, PlayState* play) {
    s32 pad[2];
    s16 quakeIndex;

    self->dyna.actor.velocity.y += -5.0f;
    self->dyna.actor.velocity.y *= 0.978f;
    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y;
    if (self->dyna.actor.world.pos.y <= self->dyna.actor.home.pos.y) {
        quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);
        Quake_SetSpeed(quakeIndex, 21536);
        Quake_SetPerturbations(quakeIndex, 4, 0, 0, 0);
        Quake_SetDuration(quakeIndex, 12);

        func_80BD5828(self);
    }
}

// 0x4E10E4, mm's BgIkanaShutter_Draw by the draw slot of the actor's profile (0x65D8AC): draws the model with a
// copy of the actor's matrix.
void FUN_004e10e4(Actor* thisx, PlayState* play) {
    BgIkanaShutter* self = (BgIkanaShutter*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
