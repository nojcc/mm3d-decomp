/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_F40_Block/z_bg_f40_block.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and the parameter, which is declared as the BgF40Block it is rather than cast from Actor.
 * func_80BC3CA4: CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's second argument (0 and 1).
 */
#include "game/actors/Bg_F40_Block/z_bg_f40_block.h"

extern "C" {

void FUN_002d0b68(BgF40Block* self, PlayState* play) {
    if (Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->actionFunc = func_80BC4344;
    }
}

void BgF40Block_Update(BgF40Block* self, PlayState* play) {
    self->actionFunc(self, play);

    Math_Vec3f_Copy(&self->dyna.actor.focus.pos, &self->dyna.actor.world.pos);
}

void func_80BC4530(BgF40Block* self, PlayState* play) {
    if (!Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
        self->actionFunc = func_80BC44F4;
    }
}

static s32 func_80BC3CA4(BgF40Block* self) {
    if (self->dyna.actor.csId == CS_ID_NONE) {
        return true;
    }

    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        return true;
    }

    CutsceneManager_Queue(self->dyna.actor.csId, 1);
    return false;
}

static void func_80BC4038(BgF40Block* self) {
    s32 temp = self->unk_160;

    self->unk_160 = self->unk_164;
    self->unk_164 = temp;
    self->unk_168 = 6;
}

void func_80BC41AC(BgF40Block* self, PlayState* play) {
    if (func_80BC3D08(self, play, true)) {
        if (!Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
            func_80BC4038(self);
            self->actionFunc = func_80BC44F4;
        }
    } else {
        self->actionFunc = func_80BC4344;
    }
}

void func_80BC4344(BgF40Block* self, PlayState* play) {
    if (func_80BC3CA4(self)) {
        self->actionFunc = func_80BC4228;
    }
}

void func_80BC43CC(BgF40Block* self, PlayState* play) {
    if (func_80BC3D08(self, play, true)) {
        if (Flags_GetSwitch(play, BGF40BLOCK_GET_SWITCH_FLAG(&self->dyna.actor))) {
            func_80BC4038(self);
            self->actionFunc = func_80BC4344;
        }
    } else {
        self->actionFunc = func_80BC44F4;
    }
}

void func_80BC44F4(BgF40Block* self, PlayState* play) {
    if (func_80BC3CA4(self)) {
        self->actionFunc = func_80BC4448;
    }
}
}
