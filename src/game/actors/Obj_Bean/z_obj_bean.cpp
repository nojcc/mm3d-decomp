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
}
