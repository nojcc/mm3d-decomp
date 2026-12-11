/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D1740 in its own unit: z_en_floormas.cpp calls it out of line. The jump is an animation index
 * (FUN_0046bf8c). unk_18E is 45 and 68, mm's 30 and 45 (45 times 3/2 is 67.5, and the bytes store 68). */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

void func_808D1740(EnFloormas* self) {
    FUN_0046bf8c(&self->skelAnime, FLOORMAS_ANIM_JUMP, 1.0f, 41.0f, 42.0f, ANIMMODE_ONCE, 5.0f);
    if ((self->actor.speed < 0.0f) || (self->actionFunc != func_808D1650)) {
        self->unk_18E = 45;
    } else {
        self->unk_18E = 68;
    }
    self->actor.gravity = -1.0f;
    self->actionFunc = func_808D17EC;
}
}
