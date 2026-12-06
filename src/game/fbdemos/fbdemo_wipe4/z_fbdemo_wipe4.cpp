/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/fbdemos/ovl_fbdemo_wipe4/z_fbdemo_wipe4.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/fbdemos/fbdemo_wipe4/z_fbdemo_wipe4.h"

#define TRANS4_GET_COLORTYPE(type) (((type) >> 1) & 3)
#define TRANS4_GET_SPEEDTYPE(type) ((type) & 1)

typedef enum TransitionWipe4Direction {
    /* 0 */ TRANS_WIPE4_DIR_IN,
    /* 1 */ TRANS_WIPE4_DIR_OUT
} TransitionWipe4Direction;

extern "C" {

void TransitionWipe4_SetType(void* thisx, s32 type) {
    TransitionWipe4* self = (TransitionWipe4*)thisx;

    if (type & TC_SET_PARAMS) {
        self->colorType = TRANS4_GET_COLORTYPE(type);
        self->speedType = TRANS4_GET_SPEEDTYPE(type);
    } else if (type == TRANS_INSTANCE_TYPE_FILL_OUT) {
        self->direction = TRANS_WIPE4_DIR_OUT;
    } else {
        self->direction = TRANS_WIPE4_DIR_IN;
    }
}
}
