/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.c.
 * EnHanabi_Update is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Hanabi/z_en_hanabi.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 30 frames a second, and 198 particles, mm's 400. About 32 words off: the order in which the particle's floats
// are loaded (0x427B90).
static void func_80B22E0C(EnHanabiStruct* arg0) {
    s32 i;

    for (i = 0; i < 198; i++, arg0++) {
        if (arg0->unk_00 == 1) {
            arg0->unk_08.x += arg0->unk_20.x * 1.5f;
            arg0->unk_08.y += arg0->unk_20.y * 1.5f;
            arg0->unk_08.z += arg0->unk_20.z * 1.5f;

            arg0->unk_20.x *= arg0->unk_14.x;
            arg0->unk_20.z *= arg0->unk_14.x;
            arg0->unk_20.y *= arg0->unk_14.x;
            arg0->unk_20.y -= 1.0f;

            arg0->unk_20.x += Rand_CenteredFloat(0.8f) * 3.0f * 0.5f;
            arg0->unk_20.y += Rand_CenteredFloat(0.8f) * 3.0f * 0.5f;
            arg0->unk_20.z += Rand_CenteredFloat(0.8f) * 3.0f * 0.5f;

            if (arg0->unk_01 > 0) {
                arg0->unk_01--;
            } else {
                arg0->unk_00 = 0;
            }
        }
    }
}

void EnHanabi_Update(Actor* thisx, PlayState* play) {
    EnHanabi* self = (EnHanabi*)thisx;

    self->actionFunc(self, play);

    func_80B22E0C(self->particles);
}
#endif
}
