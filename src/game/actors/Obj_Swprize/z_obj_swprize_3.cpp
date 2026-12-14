/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Swprize/z_obj_swprize.c.
 * func_80C2572C, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. A finished timer stops the cutscene and goes to ObjSwprize_DoNothing. */
#include "game/actors/Obj_Swprize/z_obj_swprize.h"

extern "C" {

void func_80C2572C(ObjSwprize* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            CutsceneManager_Stop(self->actor.csId);
            self->actionFunc = ObjSwprize_DoNothing;
        }
    }
}
}
