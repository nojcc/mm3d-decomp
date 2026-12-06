/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eff_tire_mark.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "global.h"

extern "C" {

void func_800AEF44(EffectTireMark* self) {
    EffectTireMarkElement* elem = &self->elements[self->numElements - 1];

    elem->flags |= EFFECT_TIRE_MARK_ELEMENT_FLAG_2;
}
}
