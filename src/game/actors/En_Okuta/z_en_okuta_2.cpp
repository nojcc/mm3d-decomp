/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Okuta/z_en_okuta.c:
 * EnOkuta_SetupWaitToAppear, which MM3D calls from EnOkuta_Hide and EnOkuta_WaitToRespawn rather than inlining it
 * (z_en_okuta.cpp; armcc would inline it in one unit). `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: it then
 * passes unk_998 to FUN_005dfd80 when set.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Okuta/z_en_okuta.h"

extern "C" {

void EnOkuta_SetupWaitToAppear(EnOkuta* self) {
    self->actor.draw = NULL;
    CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;

    if (self->unk_998 != NULL) {
        FUN_005dfd80(self->unk_998);
    }

    self->actionFunc = EnOkuta_WaitToAppear;
}
}
