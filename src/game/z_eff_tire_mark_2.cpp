/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eff_tire_mark.c.
 * EffectTireMark_Init. `this` is `self`. MM3D's: it makes a draw list and a model for the marks
 * (LOC_z_eff_tire_mark_cpp_469).
 * An element's points are cleared before its life, as the game stores them (0x38DE2C to 0x38DE4C). */
#include "global.h"
#include "z3Deff_tire_mark.h"
#include "grezzo/class_0063c030.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 38 words off: the loop that clears the elements.
static void EffectTireMark_InitElement(EffectTireMarkElement* elem) {
    elem->flags = 0;
    elem->p1.x = elem->p1.y = elem->p1.z = elem->p2.x = elem->p2.y = elem->p2.z = 0;
    elem->life = 0;
    elem->colPoly = NULL;
}

void EffectTireMark_Init(void* thisx, void* initParamsx) {
    EffectTireMark* self = (EffectTireMark*)thisx;
    EffectTireMarkInit* initParams = (EffectTireMarkInit*)initParamsx;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->elements); i++) {
        EffectTireMark_InitElement(&self->elements[i]);
    }

    self->unk600 = initParams->unk0;
    self->numElements = 0;

    if (initParams->elemDuration > 62) {
        self->elemDuration = 62;
    } else {
        self->elemDuration = initParams->elemDuration;
    }

    self->color = initParams->color;

    self->unk_60C =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_tire_mark_cpp_469)) Unk79CEC0(&D_0066E664);
    FUN_001f1a94(self->unk_60C);
    FUN_001f1e90(self->unk_60C, 0, D_0066E36C);
    self->unk_610 = FUN_00167120(FUN_001df8b8(), self->unk_60C, 0, 1);
    self->unk_610->FUN_005ee604(0);
    self->unk_610->unk_240 = 0;
}
#endif
}
