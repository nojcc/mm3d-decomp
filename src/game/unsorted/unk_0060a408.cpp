/* armcc 5.04 b82 matched TU. */
/* FUN_0060a408 (0x60A408): makes a model in the first free one of two places, sets its position and, if it is given
 * one, its material animation, looping. No assert string names the class. Written from the game's code. */
#include "global.h"

// As far as FUN_0060a408 reads it.
struct Unk60A408 {
    /* 0x00 */ char unk_00[0xC8];
    /* 0xC8 */ Model* unk_C8[2];
};

// 0x60A408
extern "C" void FUN_0060a408(Unk60A408* self, void* cmb, CmabResource* anim, f32 x, f32 y, f32 z) {
    for (u32 i = 0; i < 2; i++) {
        Model** model = &self->unk_C8[i];

        if (*model == NULL) {
            *model = (Model*)FUN_001fd6f4(FUN_001f19e8(), cmb, NULL);
            FUN_002240e8(*model, x, y, z);

            if (anim != NULL) {
                AnimPlayer* materialAnim = (*model)->materialAnim;

                materialAnim->SetAnim(anim);
                materialAnim->SetLoop(1);
            }
            return;
        }
    }
}
