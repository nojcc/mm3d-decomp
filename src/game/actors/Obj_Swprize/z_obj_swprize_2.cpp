/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Swprize/z_obj_swprize.c.
 * func_80C256AC, in its own unit so ObjSwprize_Init's inlined setups stay as they are.
 * `this` is `self`. IsNext takes 0 and Queue takes 1. The wait is 40 frames scaled by 3/2. */
#include "game/actors/Obj_Swprize/z_obj_swprize.h"

extern "C" {

static void func_80C25710(ObjSwprize* self) {
    self->timer = 40 * 3 / 2;
    self->actionFunc = func_80C2572C;
}

void func_80C256AC(ObjSwprize* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        func_80C253D0(self, play);
        func_80C25710(self);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
