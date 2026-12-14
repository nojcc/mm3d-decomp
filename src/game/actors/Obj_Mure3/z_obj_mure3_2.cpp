/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mure3/z_obj_mure3.c.
 * func_8098F5E4. Its own unit: z_obj_mure3.cpp has statics inlined into matched functions, and its data
 * section already ends at sInitChain. `this` is `self`. func_8098F66C is inlined: the action becomes
 * func_8098F680. The spawn table is sSpawnFuncs. */
#include "game/actors/Obj_Mure3/z_obj_mure3.h"

extern "C" {

void func_8098F040(ObjMure3* self, PlayState* play);
void func_8098F110(ObjMure3* self, PlayState* play);
void func_8098F220(ObjMure3* self, PlayState* play);
void func_8098F680(ObjMure3* self, PlayState* play);

static void (*sSpawnFuncs[])(ObjMure3*, PlayState*) = { func_8098F040, func_8098F110, func_8098F220 };

void func_8098F5E4(ObjMure3* self, PlayState* play) {
    if (Math3D_Dist1DSq(self->actor.projectedPos.x, self->actor.projectedPos.z) < SQ(1150.0f)) {
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        sSpawnFuncs[OBJMURE3_PARAM_RUPEEINDEX(&self->actor)](self, play);
        self->actionFunc = func_8098F680;
    }
}
}
