/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_eff_blure.c: EffectBlure_AddSpace, kept as FUN_0045189c, the name include/functions.h declares it by
 * (with a void* argument). MM3D differences:
 * - EffectBlureElement is 0x24 bytes and numElements is at 0x260 (EffectBlureInit1 in include/functions.h);
 * - the new element is reached by index, not through mm's `elem` pointer (the game indexes the array for each store).
 * FUN_004ee3e4 (0x4EE3E4), MM3D's own, is the unk_18 of the trails' entries in sEffectInfoTable, which
 * Effect_DestroyAll runs: it frees the Unk1F202C in D_007987D8. The two calls it makes on each first are NOPs in
 * the game (symbols/removed.csv). Written from the game's code.
 */
#include "global.h"
#include "grezzo/class_0063c740.h"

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

void FUN_004ee3e4(void) {
    for (s32 i = 0; i < ARRAY_COUNT(D_007987D8); i++) {
        if (D_007987D8[i] != NULL) {
            RemovedCall(D_007987D8[i]);
            RemovedCall(D_007987D8[i]);
            FUN_001dace8(D_0072F7F0, D_007987D8[i]);
            D_007987D8[i] = NULL;
        }
    }
}
}
