/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eff_blure.c: EffectBlure_AddSpace, kept as FUN_0045189c, the name include/functions.h declares it by
 * (with a void* argument). MM3D differences:
 * - EffectBlureElement is 0x24 bytes and numElements is at 0x260 (EffectBlureInit1 in include/functions.h);
 * - the new element is reached by index, not through mm's `elem` pointer (the game indexes the array for each store).
 */
#include "global.h"

extern "C" {

void FUN_0045189c(void* thisx) {
    EffectBlure* self = (EffectBlure*)thisx;
    s32 numElements;

    if (self != NULL) {
        numElements = self->numElements;
        if (numElements < ARRAY_COUNT(self->elements)) {
            self->elements[numElements].state = 0;
            self->elements[numElements].timer = 1;
            self->numElements++;
        }
    }
}
}
