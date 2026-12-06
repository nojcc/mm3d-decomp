/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_fbdemo_circle.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "global.h"

typedef enum {
    /* 0 */ TRANS_CIRCLE_DIR_IN,
    /* 1 */ TRANS_CIRCLE_DIR_OUT
} TransitionCircleDirection;

extern "C" {

void TransitionCircle_Update(void* thisx, s32 updateRate) {
    TransitionCircle* self = (TransitionCircle*)thisx;
    s32 unused = updateRate ? 0 : 0;

    self->isDone = Math_StepToF(&self->referenceRadius, self->targetRadius, self->stepValue);
}

void TransitionCircle_SetType(void* thisx, s32 type) {
    TransitionCircle* self = (TransitionCircle*)thisx;

    if (type & TC_SET_PARAMS) {
        self->maskType = FBDEMO_CIRCLE_GET_MASK_TYPE(type);
    } else if (type == TRANS_INSTANCE_TYPE_FILL_OUT) {
        self->direction = TRANS_CIRCLE_DIR_OUT;
    } else {
        self->direction = TRANS_CIRCLE_DIR_IN;
    }
}
}
