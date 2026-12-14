/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.c.
 * func_80B23894, in its own unit so the static in z_en_hanabi.cpp stays inlined. `this` is `self`.
 * MM3D counts the 198 particles whose first byte is 1, and kills the actor when none are. */
#include "game/actors/En_Hanabi/z_en_hanabi.h"

extern "C" {

void func_80B23894(EnHanabi* self, PlayState* play) {
    func_80B236C8(self, play, 0);

    s32 count = 0;
    s32 i;

    for (i = 0; i < 198; i++) {
        if (self->particles[i].unk_00 == 1) {
            count++;
        }
    }
    if (count == 0) {
        Actor_Kill(&self->actor);
    }
}
}
