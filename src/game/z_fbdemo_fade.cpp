/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_fbdemo_fade.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; MM3D's TransitionFade is in
 * include/z3Dplay.h. */
#include "global.h"

typedef enum TransitionFadeDirection {
    /* 0 */ TRANS_FADE_DIR_IN,
    /* 1 */ TRANS_FADE_DIR_OUT
} TransitionFadeDirection;

typedef enum TransitionFadeType {
    /* 0 */ TRANS_FADE_TYPE_NONE,
    /* 1 */ TRANS_FADE_TYPE_ONE_WAY,
    /* 2 */ TRANS_FADE_TYPE_FLASH
} TransitionFadeType;

extern "C" {

void TransitionFade_SetType(void* thisx, s32 type) {
    TransitionFade* self = (TransitionFade*)thisx;

    if (type == TRANS_INSTANCE_TYPE_FILL_OUT) {
        self->type = TRANS_FADE_TYPE_ONE_WAY;
        self->direction = TRANS_FADE_DIR_OUT;
    } else if (type == TRANS_INSTANCE_TYPE_FILL_IN) {
        self->type = TRANS_FADE_TYPE_ONE_WAY;
        self->direction = TRANS_FADE_DIR_IN;
    } else if (type == TRANS_INSTANCE_TYPE_FADE_FLASH) {
        self->type = TRANS_FADE_TYPE_FLASH;
    } else {
        self->type = TRANS_FADE_TYPE_NONE;
    }
}
}
