/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Crace_Movebg/z_bg_crace_movebg.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in
 * BgCraceMovebg_ClosingDoor_SetupWaitToClose: closeWaitTimer is the params' wait times 10 scaled by 3 / 2 for 30
 * frames a second and rounded, `(s32)(wait * 10 * 3.0f / 2.0f + 0.5f)` (mm's `wait * 10`).
 * BgCraceMovebg_Destroy frees the model with func_0048E654 after mm's body. */
#include "game/actors/Bg_Crace_Movebg/z_bg_crace_movebg.h"

extern "C" {

static void BgCraceMovebg_OpeningDoor_SetupOpen(BgCraceMovebg* self, PlayState* play) {
    self->targetDoorHeight = 180.0f;
    self->actionFunc = BgCraceMovebg_OpeningDoor_Open;
}

void BgCraceMovebg_OpeningDoor_Idle(BgCraceMovebg* self, PlayState* play) {
    if (Flags_GetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(&self->dyna.actor))) {
        BgCraceMovebg_OpeningDoor_SetupOpen(self, play);
    }
}
static void BgCraceMovebg_ClosingDoor_SetupDoNothing(BgCraceMovebg* self, PlayState* play) {
    self->doorHeight = self->targetDoorHeight = 0.0f;
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + self->doorHeight;
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_STONEDOOR_STOP);
    self->actionFunc = BgCraceMovebg_ClosingDoor_DoNothing;
}

void BgCraceMovebg_ClosingDoor_Close(BgCraceMovebg* self, PlayState* play) {
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + self->doorHeight;
    BgCraceMovebg_ClosingDoor_CheckIfPlayerIsBeyondDoor(self, play);

    if (Math_StepToF(&self->doorHeight, 0.0f, 1.0f)) {
        if (!(self->stateFlags & BG_CRACE_MOVEBG_FLAG_PLAYER_IS_BEYOND_DOOR) &&
            !Flags_GetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(&self->dyna.actor) + 1)) {
            play->haltAllActors = true;
            func_80169FDC(play);
            Audio_PlaySfx(NA_SE_OC_ABYSS);
        }

        BgCraceMovebg_ClosingDoor_SetupDoNothing(self, play);
    } else {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_STONEDOOR_CLOSE_S);
    }
}

static void BgCraceMovebg_ClosingDoor_SetupWaitToClose(BgCraceMovebg* self, PlayState* play) {
    self->closeWaitTimer = (s32)(BG_CRACE_MOVEBG_GET_CLOSE_WAIT_TIMER(&self->dyna.actor) * 10 * 3.0f / 2.0f + 0.5f);
    self->targetDoorHeight = 180.0f;
    self->doorHeight = 180.0f;
    self->actionFunc = BgCraceMovebg_ClosingDoor_WaitToClose;
}

static void BgCraceMovebg_ClosingDoor_SetupClose(BgCraceMovebg* self, PlayState* play) {
    self->actionFunc = BgCraceMovebg_ClosingDoor_Close;
}

void BgCraceMovebg_ClosingDoor_Idle(BgCraceMovebg* self, PlayState* play) {
    self->dyna.actor.world.pos.y = self->dyna.actor.home.pos.y + self->doorHeight;
    BgCraceMovebg_ClosingDoor_CheckIfPlayerIsBeyondDoor(self, play);

    if (self->stateFlags & BG_CRACE_MOVEBG_FLAG_BUTLER_IS_BEYOND_DOOR) {
        BgCraceMovebg_ClosingDoor_SetupWaitToClose(self, play);
    }

    if (Flags_GetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(&self->dyna.actor))) {
        BgCraceMovebg_ClosingDoor_SetupClose(self, play);
    }
}

void BgCraceMovebg_Destroy(Actor* thisx, PlayState* play) {
    BgCraceMovebg* self = (BgCraceMovebg*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    if (!(self->stateFlags & BG_CRACE_MOVEBG_FLAG_ALREADY_LOADED)) {
        switch (BG_CRACE_MOVEBG_GET_TYPE(&self->dyna.actor)) {
            case BG_CRACE_MOVEBG_TYPE_CLOSING:
            case BG_CRACE_MOVEBG_TYPE_UNUSED_CLOSING:
                Flags_UnsetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(thisx));
                Flags_UnsetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(thisx) + 1);
                break;

            case BG_CRACE_MOVEBG_TYPE_OPENING:
                Flags_UnsetSwitch(play, BG_CRACE_MOVEBG_GET_SWITCH_FLAG(thisx));
                break;
        }
    }
    func_0048E654(&self->model);
}

// 0x4D4374, mm's BgCraceMovebg_Draw by the draw slot of the actor's profile (0x65C6B0): draws the model with a
// copy of the actor's matrix.
void FUN_004d4374(Actor* thisx, PlayState* play) {
    BgCraceMovebg* self = (BgCraceMovebg*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
