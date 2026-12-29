/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.c.
 * EnSyatekiDekunuts_SetupWaitForSignal. `this` is `self`. MM3D's: FUN_0051693c starts the animation by handle, and
 * prevPos is copied a float at a time (CopyVec3f). */
#include "game/actors/En_Syateki_Dekunuts/z_en_syateki_dekunuts.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// About 15 words off: the registers of the copies of home and world.
void EnSyatekiDekunuts_SetupWaitForSignal(EnSyatekiDekunuts* self) {
    FUN_0051693c(&self->skelAnime, &D_006843F8, 0.0f);

    self->actor.speed = 0.0f;
    self->actor.world = self->actor.home;
    CopyVec3f(&self->actor.prevPos, &self->actor.home.pos);
    self->actor.shape.rot = self->actor.world.rot;

    self->timer = 0;
    self->unk_1DC = 0;

    if (SG_DEKU_GET_TYPE(&self->actor) != SG_DEKU_TYPE_BONUS) {
        self->isAlive = true;
    }

    self->actionFunc = EnSyatekiDekunuts_WaitForSignal;
}
#endif
}
