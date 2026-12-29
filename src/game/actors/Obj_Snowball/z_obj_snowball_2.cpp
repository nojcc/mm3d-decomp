/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.c.
 * func_80B0457C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Snowball/z_obj_snowball.h"

extern "C" {

#ifdef NON_MATCHING
void func_80B0457C(ObjSnowball* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        func_80B03FF8(self, play);
        self->unk_20B = 1;
        if (self->unk_20A == 0) {
            FUN_00445010(self, play);
        } else {
            FUN_004454e4(self, play);
        }
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
