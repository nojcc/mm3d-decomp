/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eff_tire_mark.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EffectTireMark_Update is NON_MATCHING: see the comment on it. */
#include "global.h"

extern "C" {

void func_800AEF44(EffectTireMark* self) {
    EffectTireMarkElement* elem = &self->elements[self->numElements - 1];

    elem->flags |= EFFECT_TIRE_MARK_ELEMENT_FLAG_2;
}

#ifdef NON_MATCHING
// 5 words off: the registers in the copy of each element.
static void EffectTireMark_InitElement(EffectTireMarkElement* elem) {
    elem->flags = 0;
    elem->p1.x = elem->p1.y = elem->p1.z = elem->p2.x = elem->p2.y = elem->p2.z = 0;
    elem->life = 0;
    elem->colPoly = NULL;
}

s32 EffectTireMark_Update(void* thisx) {
    EffectTireMark* self = (EffectTireMark*)thisx;
    s32 i;
    s32 j;

    if (self->numElements == 0) {
        return 0;
    }

    for (i = 0; i < self->numElements; i++) {
        self->elements[i].life--;
    }

    if (self->elements[0].life <= 0) {
        for (j = 0; j < ARRAY_COUNT(self->elements) - 1; j++) {
            self->elements[j] = self->elements[j + 1];
        }

        EffectTireMark_InitElement(&self->elements[j]);

        self->numElements--;
        if (self->numElements < 0) {
            self->numElements = 0;
        }
        return 0;
    }

    return 0;
}
#endif
}
