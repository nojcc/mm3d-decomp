/* armcc 5.04 b82 matched TU. */
/* FUN_003c18ec (0x3C18EC): shrinks the bean over its last 30 frames, then removes it. Written from the game's code. */
#include "z_obj_bean.h"

extern "C" {

void FUN_003c18ec(Actor* thisx) {
    ObjBean* self = (ObjBean*)thisx;
    if (self->unk_1B2 <= 0) {
        Actor_Kill(thisx);
    } else if (self->unk_1B2 <= 30) {
        thisx->scale.x *= 0.925f;
        thisx->scale.y *= 0.925f;
        thisx->scale.z *= 0.925f;
        self->unk_274 *= 0.925f;
    }
}
}
