/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Suttari/z_en_suttari.c.
 * func_80BADE14. Its own file, so the other units' statics stay inlined.
 * MM3D's: the walk speed approaches 4, and unk_B30 is set where mm moves the actor with gravity. */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

void func_80BADE14(EnSuttari* self, PlayState* play) {
    func_80BABA90(self, 1, 2);
    if (self->unk1F4[1] == -0x63) {
        self->actor.speed = 0.0f;
    } else {
        self->unk3F2 = self->headRot.y;
        Math_ApproachF(&self->actor.speed, 4.0f, 0.2f, 0.5f);
    }
    self->unk_B30 = 1;
}
}
