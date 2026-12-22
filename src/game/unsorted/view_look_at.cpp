/* armcc 5.04 b82 matched TU. */
/* FUN_001844bc (0x1844BC): mm's View_LookAt: sets the eye, the point looked at and the up direction. Written from the
 * game's code. */
#include "global.h"

struct Unk1844BCVec {
    Unk1844BCVec& operator=(const Unk1844BCVec& o) {
        CopyF32(&x, &o.x);
        CopyF32(&y, &o.y);
        CopyF32(&z, &o.z);
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size = 0xC

typedef struct Unk1844BC {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ Unk1844BCVec eye;
    /* 0x34 */ Unk1844BCVec at;
    /* 0x40 */ Unk1844BCVec up;
} Unk1844BC; // size = 0x4C

extern "C" {

void FUN_001844bc(Unk1844BC* view, Unk1844BCVec* eye, Unk1844BCVec* at, Unk1844BCVec* up) {
    if (eye->x == at->x && eye->z == at->z) {
        eye->z += 0.1f;
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    view->eye.x = eye->x;
    view->eye.y = eye->y;
    CopyF32(&view->eye.z, &eye->z);
    view->at = *at;
    view->up = *up;
}
}
