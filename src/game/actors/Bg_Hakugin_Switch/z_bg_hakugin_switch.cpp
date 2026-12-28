/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Hakugin_Switch/z_bg_hakugin_switch.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's own
 * constants and calls:
 * - the timers are MM3D's (unk_1B0 780, unk_1BF 75 and 60 where mm has 480, 50 and 40), and the sound ids
 *   are u32 (MM3D's 0x1000xxx);
 * - CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1);
 * - func_80B15E78 and func_80B16400 have no rumble: the 3DS has none, and the game calls neither
 *   DynaPolyActor_IsPlayerOnTop nor Rumble_Request there;
 * - a switch with BGHAKUGINSWITCH_GET_20 set disables its collision when pressed down (func_80B16494, inlined in
 *   func_80B16400) and enables it again when released (func_80B16520), with FUN_004d66a0 and FUN_004e9810,
 *   mm's DynaPoly_DisableCollision and DynaPoly_EnableCollision.
 * func_80B15A68, func_80B15E78 and func_80B160DC do not match yet (NON_MATCHING).
 * FUN_0044692c is mm's func_80B163C4: the press sound, unk_1C0 cleared, then func_80B16400. The sound is
 * NA_SE_EV_STONE_SWITCH_ON.
 * func_80B15790, func_80B157C4, func_80B15F3C, func_80B16180 and func_80B16494 are static
 * here because MM3D inlines them.
 * FUN_004d58e8 (mm's BgHakuginSwitch_Destroy) also frees MM3D's model (0x4D5910). */
#include "game/actors/Bg_Hakugin_Switch/z_bg_hakugin_switch.h"

extern "C" {

void func_80B15A68(BgHakuginSwitch* self, PlayState* play);
void func_80B15E78(BgHakuginSwitch* self, PlayState* play);
void func_80B160DC(BgHakuginSwitch* self, PlayState* play);
void func_80B161A0(BgHakuginSwitch* self, PlayState* play);
void func_80B16400(BgHakuginSwitch* self, PlayState* play);
void func_80B165E0(BgHakuginSwitch* self, PlayState* play);

static void func_80B15790(BgHakuginSwitch* self, u32 sfxId) {
    if (self->unk_1B2 <= 0) {
        Actor_PlaySfx(&self->dyna.actor, sfxId);
    }
}

static void func_80B157C4(BgHakuginSwitch* self, u32 arg1) {
    if (self->unk_1B2 <= 0) {
        Actor_PlaySfx_Flagged(&self->dyna.actor, arg1);
    }
}

#ifdef NON_MATCHING
// 7 words off: the entry pointer and self + 0x200 in swapped registers (r5/r6).
void func_80B15A68(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* s = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];
    s32 sp18 = !(s->unk_14 & 0x40);

    if (CutsceneManager_IsNext(self->curCsId, 0)) {
        if (sp18) {
            CutsceneManager_StartWithPlayerCs(self->curCsId, &self->dyna.actor);
            self->unk_1BF = 60;
        }
        self->unk_1B4(self, play);
    } else if (sp18) {
        CutsceneManager_Queue(self->curCsId, 1);
    }
}
#endif

void func_80B15B1C(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* s = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    self->dyna.actor.world.pos.y = s->unk_0 + self->dyna.actor.home.pos.y;
    self->unk_1C0 = 1;
    self->unk_1B0 = 780;
    self->actionFunc = func_80B15B74;
}

// mm's func_80B15E0C; FUN_ until a placed caller names it (symbols/functions.csv).
void FUN_0046e580(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* s = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    if ((s->unk_14 & 0x80)) {
        func_80B15790(self, 0x10002A5);
    }
    self->unk_1C0 = 0;
    self->actionFunc = func_80B15E78;
}

static void func_80B15F3C(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* s = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    self->dyna.actor.world.pos.y = s->unk_4 + self->dyna.actor.home.pos.y;
    self->unk_1C0 = 0;
    self->actionFunc = func_80B15F88;
}

#ifdef NON_MATCHING
// 11 words off: the table base and the entry in swapped registers (r5/r6).
void func_80B15E78(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* sp20 = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    if (Math_StepToF(&self->dyna.actor.world.pos.y, sp20->unk_4 + self->dyna.actor.home.pos.y, sp20->unk_C)) {
        func_80B15F3C(self, play);
    } else if (!(sp20->unk_14 & 0x80)) {
        func_80B157C4(self, 0x1000274);
    }
}
#endif

// mm's func_80B1606C; FUN_ until a placed caller names it (symbols/functions.csv).
void FUN_0046e4d0(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* s = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    if (s->unk_14 & 0x80) {
        func_80B15790(self, 0x10002B6);
    }
    self->unk_1C0 = 1;
    self->actionFunc = func_80B160DC;
}

#ifdef NON_MATCHING
// 176 bytes where the game has 140: armcc inlines func_80B15B1C, which the game calls.
void func_80B160DC(BgHakuginSwitch* self, PlayState* play) {
    BgHakuginSwitchStruct* sp18 = &D_80B1688C[BGHAKUGINSWITCH_GET_7(&self->dyna.actor)];

    if (Math_StepToF(&self->dyna.actor.world.pos.y, sp18->unk_0 + self->dyna.actor.home.pos.y, sp18->unk_8)) {
        func_80B15B1C(self, play);
    } else if (!(sp18->unk_14 & 0x80)) {
        func_80B157C4(self, 0x10003C8);
    }
}
#endif

static void func_80B16180(BgHakuginSwitch* self, BgHakuginSwitchUnkFunc func, s32 arg2, s32 csId) {
    self->unk_1B4 = func;
    self->unk_1BE = arg2;
    self->curCsId = csId;
    self->actionFunc = func_80B161A0;
}

void func_80B161A0(BgHakuginSwitch* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->curCsId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->curCsId, &self->dyna.actor);
        if (self->unk_1BE != 0) {
            Flags_SetSwitch(play, BGHAKUGINSWITCH_GET_SWITCH_FLAG(&self->dyna.actor));
        } else {
            Flags_UnsetSwitch(play, BGHAKUGINSWITCH_GET_SWITCH_FLAG(&self->dyna.actor));
        }
        self->unk_1BF = 75;
        self->unk_1B4(self, play);
    } else {
        CutsceneManager_Queue(self->curCsId, 1);
    }
}

static void func_80B16494(BgHakuginSwitch* self, PlayState* play) {
    self->unk_1C0 = 0;
    self->dyna.actor.world.pos.y = (self->dyna.actor.home.pos.y - (1800.0f * self->dyna.actor.scale.y)) + 2.0f;
    if ((BGHAKUGINSWITCH_GET_7(&self->dyna.actor) == 1) && (self->dyna.actor.category != ACTORCAT_PROP)) {
        Actor_ChangeCategory(play, &play->actorCtx, &self->dyna.actor, ACTORCAT_PROP);
    }
    if (BGHAKUGINSWITCH_GET_20(&self->dyna.actor)) {
        FUN_004d66a0(play, &play->colCtx.dyna, self->dyna.bgId);
    }
    self->actionFunc = func_80B16520;
}

void func_80B16400(BgHakuginSwitch* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y,
                     (self->dyna.actor.home.pos.y + 2.0f) - (1800.0f * self->dyna.actor.scale.y), 10.0f)) {
        func_80B16494(self, play);
    }
}

void func_80B165A0(BgHakuginSwitch* self, PlayState* play) {
    func_80B15790(self, 0x10002B6);
    self->unk_1C0 = 1;
    self->actionFunc = func_80B165E0;
    if (BGHAKUGINSWITCH_GET_20(&self->dyna.actor)) {
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
    }
}

void func_80B16520(BgHakuginSwitch* self, PlayState* play) {
    if (!Flags_GetSwitch(play, BGHAKUGINSWITCH_GET_SWITCH_FLAG(&self->dyna.actor))) {
        if (BGHAKUGINSWITCH_GET_7(&self->dyna.actor) == 1) {
            func_80B16180(self, func_80B165A0, 0, self->additionalCsId);
        } else {
            func_80B165A0(self, play);
        }
    }
}

void func_80B165E0(BgHakuginSwitch* self, PlayState* play) {
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.home.pos.y, 6.0f)) {
        func_80B16244(self, play);
    }
}

void FUN_0044692c(BgHakuginSwitch* self, PlayState* play) {
    func_80B15790(self, NA_SE_EV_STONE_SWITCH_ON);
    self->unk_1C0 = 0;
    self->actionFunc = func_80B16400;
}

void FUN_004d58e8(Actor* thisx, PlayState* play) {
    BgHakuginSwitch* self = (BgHakuginSwitch*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(thisx, &self->model, NULL);
}
}
