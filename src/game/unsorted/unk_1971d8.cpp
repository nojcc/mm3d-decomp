/* armcc 5.04 b82 matched TU. */
/* Unk1971D8's constructor (0x1698A0), destructor (0x16999C) and FUN_0016979c (0x16979C), which frees its models and
 * buffers (include/unk_198690.h). The destructor has that function's body inlined. FUN_0016979c goes twice over each
 * element's one model and CMB (0x169828 to 0x169850, and 0x169A2C to 0x169A50 in the destructor). Written from the
 * game's code. */
#include "global.h"
#include "unk_198690.h"

Unk1971D8::Unk1971D8() {
    unk_4168 = -1.0f;
    unk_416C = 0.0f;
    unk_4170 = -1.0f;
    unk_4174 = 0;
    unk_4176 = 0;
    unk_4178 = 1;
    unk_4179 = 0;

    for (u32 i = 0; i < 2; i++) {
        Unk17F1F4* element = &unk_0000[i];

        for (u32 j = 0; j < 3; j++) {
            Unk196C44* part = &element->unk_0000[j];

            for (u32 k = 0; k < 2; k++) {
                part->cmbs[k] = NULL;
                part->models[k] = NULL;
                part->unk_5AC[k] = 0;
                part->unk_5B4[k] = 0;
                part->unk_5BC[k] = NULL;
            }
        }
        element->cmb = NULL;
        element->model = NULL;
    }
}

Unk1971D8::~Unk1971D8() {
    FUN_0016979c();
}

void Unk1971D8::FUN_0016979c() {
    Unk1097F4* mgr = FUN_001f19e8();

    for (u32 i = 0; i < 2; i++) {
        Unk17F1F4* element = &unk_0000[i];

        for (u32 j = 0; j < 3; j++) {
            Unk196C44* part = &element->unk_0000[j];

            for (u32 k = 0; k < 2; k++) {
                if (part->models[k] != NULL) {
                    FUN_001ee4b4(mgr, part->models[k]);
                    part->models[k] = NULL;
                }
                part->cmbs[k] = NULL;
                part->unk_5AC[k] = 0;
                part->unk_5B4[k] = 0;
                FUN_001dace8(D_0072F7F0, part->unk_5BC[k]);
                part->unk_5BC[k] = NULL;
            }
        }

        // Two passes over the element's one model.
        for (u32 k = 0; k < 2; k++) {
            if (element->model != NULL) {
                FUN_001ee4b4(mgr, element->model);
                element->model = NULL;
            }
            element->cmb = NULL;
        }

        element->unk_20B0 = element->unk_20B1 = 0;
    }

    unk_4174 = unk_4176 = 0xFFFF;
    unk_4168 = 0.0f;
}
