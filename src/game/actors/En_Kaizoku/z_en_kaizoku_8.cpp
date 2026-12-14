/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_SetupReady, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The fighting idle is animation 0 and the ready action is 1. The shadow scale is
 * stored before the action. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_SetupReady(EnKaizoku* self) {
    self->actor.speed = 0.0f;
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_FIGHTING_IDLE);
    self->actor.shape.shadowScale = 90.0f;
    self->action = KAIZOKU_ACTION_READY;
    self->actionFunc = EnKaizoku_Ready;
}
}
