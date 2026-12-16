/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fz/z_en_fz.c: EnFz_SetupWait, which
 * EnFz_Appear (z_en_fz.cpp) calls out of line. Body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's main timer of 150 (mm's 5 * 20, scaled for 30 frames a second).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * world.pos.z is copied with CopyF32, and the position is copied right after state is cleared (the game's order;
 * mm copies it after the timers). */
#include "game/actors/En_Fz/z_en_fz.h"

extern "C" {

#ifdef NON_MATCHING
// 24 words off: register allocation. The game keeps self + 0x1000, + 0x1400, + 0x1600 and + 0x1700 in ip, r3, r4
// and r1 and reads originPos.z from the + 0x1400 base; armcc uses r4, ip, r1 and r2 and reads it from + 0x1600.
void EnFz_SetupWait(EnFz* self) {
    self->state = FZ_STATE_HIDDEN;
    self->actor.world.pos.x = self->originPos.x;
    self->actor.world.pos.y = self->originPos.y;
    CopyF32(&self->actor.world.pos.z, &self->originPos.z);
    self->unkBD2 = 0;
    self->unkBD0 = 0;
    self->mainTimer = 150;

    if (ENFZ_GET_APPEAR_TYPE(&self->actor)) {
        self->state = FZ_STATE_CHANGING;
        self->mainTimer = 10;
        self->unkBD2 = 4000;
        self->actionFunc = EnFz_Appear;
    } else {
        self->actionFunc = EnFz_Wait;
    }
}
#endif
}
