/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.c.
 * ObjKibako2_Update. `this` is `self`. The quiet gap is 12 frames (mm's 8) and the roll delay is
 * FUN_001f7488(40, 40), mm's Rand_S16Offset(40, 80). */
#include "game/actors/Obj_Kibako2/z_obj_kibako2.h"

#define NA_SE_EN_STALGOLD_ROLL 0x1000642

extern "C" {

#ifdef NON_MATCHING
// 21 words off, one long. The timer is loaded through a pool offset into r0; the game adds 0x200 and loads it into
// r1, and that register choice runs through the flag byte and the sfx. The quiet gap is 12 and the roll delay is
// FUN_001f7488(40, 40).
void ObjKibako2_Update(Actor* thisx, PlayState* play) {
    ObjKibako2* self = (ObjKibako2*)thisx;

    if (self->unk_1AC != 0) {
        play->actorCtx.flags |= ACTORCTX_FLAG_3;
    }

    if (self->skulltulaNoiseTimer >= 0) {
        if (self->skulltulaNoiseTimer == 0) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EN_STALGOLD_ROLL);
            if (Rand_ZeroOne() < 0.1f) {
                self->skulltulaNoiseTimer = FUN_001f7488(40, 40);
            } else {
                self->skulltulaNoiseTimer = 12;
            }
        } else {
            self->skulltulaNoiseTimer--;
        }
    }
    self->actionFunc(self, play);
}
#endif
}
