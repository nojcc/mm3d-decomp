/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80938958(ObjBean* self, PlayState* play) {
    if (!DynaPolyActor_IsPlayerAbove(&self->dyna)) {
        func_80938804(self);
    }
    func_80936F24(self);
}

static void func_8093876C(ObjBean* self) {
    self->actionFunc = func_80938780;
}

void func_80938728(ObjBean* self, PlayState* play) {
    if (self->unk_200 != 0) {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        func_8093876C(self);
    }
}

static void func_80938408(ObjBean* self) {
    Actor_SetScale(&self->dyna.actor, 0.01f);
    self->actionFunc = func_80938444;
}

void func_809383D0(ObjBean* self, PlayState* play) {
    if (self->unk_1B2 <= 0) {
        self->unk_1FE |= 4;
        func_80938408(self);
    }
}
static void func_80937C30(ObjBean* self) {
    self->unk_1E8 = func_80937CA0;
    self->unk_1EC = FUN_001f7488(12, 40);
    self->unk_1F0 = FUN_001f7488(200, 400);
    self->unk_1F2 = 20;
    self->unk_1F6 = FUN_00376320(100, 800);
    self->unk_1F8 = 20;
}

void func_809385A8(ObjBean* self, PlayState* play) {
    s32 pad;
    s16 sp22;

    self->unk_1AC += 10667;
    self->unk_1AE -= 133;
    sp22 = 6372.0f - (Math_SinS(self->unk_1AC) * self->unk_1AE);
    self->dyna.actor.scale.y = Math_SinS(sp22) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(sp22) * 0.12207746f;
    if (self->unk_1AE < 0) {
        func_80937C30(self);
        func_80937FB0(self);
    }
}
}
