/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Crow/z_en_syateki_crow.c.
 * EnSyatekiCrow_WaitToMove in its own unit: defining it in z_en_syateki_crow.cpp reschedules EnSyatekiCrow_Fly.
 * The wait is (mod * 30) + 30 (mm's (mod * 20) + 20). The timer is on the left of the compare: that is the
 * order the bytes compare. */
#include "game/actors/En_Syateki_Crow/z_en_syateki_crow.h"

extern "C" {

void EnSyatekiCrow_WaitToMove(EnSyatekiCrow* self, PlayState* play) {
    if (self->waitTimer <= ((SG_GUAY_GET_WAIT_MOD(&self->actor) * 30) + 30)) {
        self->waitTimer++;
    } else {
        Actor_PlaySfx(self->actor.parent, NA_SE_EN_KAICHO_CRY);
        self->waitTimer = 0;
        self->actor.speed = SG_GUAY_GET_SPEED_MOD(&self->actor) + 6.0f;
        self->actor.gravity = -0.5f;
        self->actionFunc = EnSyatekiCrow_Fly;
    }
}
}
