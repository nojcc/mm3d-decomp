/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_en_a_keep.c: FUN_003c9a6c, mm's EnAObj_Destroy by the destroy slot of the actor's profile (0x670704).
 * `this` is `self`. MM3D's also frees the model.
 * FUN_005681fc (0x5681FC), by its body mm's EnAObj_Talk: once the textbox closes, goes back to FUN_0056d150
 * (candidate EnAObj_Idle). */
#include "game/actors/En_A_Obj/z_en_a_obj.h"

extern "C" {

void FUN_003c9a6c(Actor* thisx, PlayState* play) {
    EnAObj* self = (EnAObj*)thisx;

    Collider_DestroyCylinder(play, &self->collision);
    FUN_004d196c(self, &self->model, NULL);
}

void FUN_005681fc(EnAObj* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = FUN_0056d150;
    }
}
}
