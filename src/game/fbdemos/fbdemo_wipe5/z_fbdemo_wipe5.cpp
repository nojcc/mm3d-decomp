/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/fbdemos/ovl_fbdemo_wipe5/z_fbdemo_wipe5.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/fbdemos/fbdemo_wipe5/z_fbdemo_wipe5.h"

extern "C" {

void TransitionWipe5_Update(void* thisx, s32 updateRate) {
    TransitionWipe5* self = (TransitionWipe5*)thisx;

    if (self->unk_10 == 0) {
        self->isDone = true;
    } else {
        self->unk_0C += (self->unk_08 * 3.0f) / updateRate;
        if (self->unk_0C >= 1.0f) {
            self->unk_0C = 1.0f;
            self->isDone = true;
        }
    }
}

void TransitionWipe5_SetType(void* thisx, s32 type) {
    TransitionWipe5* self = (TransitionWipe5*)thisx;

    if (type & 0x80) {
        self->unk_11 = 0;
        self->unk_12 = type & 1;
    } else if (type == TRANS_INSTANCE_TYPE_FILL_OUT) {
        self->unk_10 = 1;
    } else {
        self->unk_10 = 0;
    }
}
}
