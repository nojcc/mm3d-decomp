/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.c. Function bodies unchanged but for `this`, which is `self`
 * in C++ as in zeldaret/oot3d. FUN_004c7d90 is mm's func_80B7F564 (the draw), which MM3D writes as a model draw at
 * the actor's modelMtx (FUN_001fe898, FUN_0020a898); it is named by address because 32 game functions share its
 * code. */
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

void func_80B7F0A4(BgIkanaBlock* self) {
    self->unk_22B = 0;
    self->unk_22C &= ~7;
    self->unk_22C |= 1;
    self->actionFunc = func_80B7F0D0;
}

#ifdef NON_MATCHING
// 5 words off: the actor stays in r4 where the game keeps actor+0x200 in r5 for the byte loads, and two moves are
// scheduled the other way round.
void BgIkanaBlock_Update(Actor* thisx, PlayState* play) {
    BgIkanaBlock* self = (BgIkanaBlock*)thisx;

    if ((self->dyna.actor.shape.rot.x != self->unk_224.x) || (self->dyna.actor.shape.rot.y != self->unk_224.y) ||
        (self->dyna.actor.shape.rot.z != self->unk_224.z)) {
        self->unk_224 = self->dyna.actor.shape.rot;
        func_80B7ED54(self);
    }

    self->actionFunc(self, play);

    Actor_SetFocus(&self->dyna.actor, 30.0f);

    if (self->unk_22E != 0) {
        if (self->unk_22F > 0) {
            self->unk_22F--;
            CutsceneManager_Stop(self->dyna.actor.csId);
            self->unk_22E = 0;
        } else if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
            self->unk_22F = 45;
        } else {
            CutsceneManager_Queue(self->dyna.actor.csId, 1);
        }
    }
}
#endif

void FUN_004c7d90(Actor* thisx, PlayState* play) {
    BgIkanaBlock* self = (BgIkanaBlock*)thisx;

    FUN_001fe898(self->model, &thisx->modelMtx);
    FUN_0020a898(self->model, 0);
}
}
