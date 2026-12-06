/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hariko/z_obj_hariko.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ObjHariko it is rather than cast from Actor; ObjHariko_CheckForQuakes and ObjHariko_SetupBobHead are
 * static here because MM3D inlines them. */
#include "game/actors/Obj_Hariko/z_obj_hariko.h"

extern "C" {

static void ObjHariko_SetupBobHead(ObjHariko* self) {
    self->bobbleStep = 2730.0f;
    self->unk208 = 0;
    self->actionFunc = ObjHariko_BobHead;
}

static void ObjHariko_CheckForQuakes(ObjHariko* self) {
    if (Quake_GetNumActiveQuakes() != 0) {
        ObjHariko_SetupBobHead(self);
    }
}

void ObjHariko_Update(ObjHariko* self, PlayState* play) {
    self->actionFunc(self, play);
    ObjHariko_CheckForQuakes(self);
}
}
