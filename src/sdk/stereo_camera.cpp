/* RVCT 4.1 b1049 matched TU. */
/* FUN_0012308c (0x12308C): sets the stereo camera from the scene camera's view matrix. FUN_00123414 inverts it and
 * gives the camera's position and its three axes, each one unit long. One of five functions of the SDK's stereo camera
 * code, none with a confirmed name (docs/sdk.md). Written from the game's code. */
#include "global.h"

struct Unk12308C {
    /* 0x00 */ f32 unk_00[6]; // the view's edges, two and two, then near and far
    /* 0x18 */ Vec3f position;
    /* 0x24 */ Vec3f axes[3]; // right, up and forward
};

extern "C" {

void FUN_0012308c(Unk12308C* self, MtxF* viewMtx) {
    Vec3f axes[3];

    FUN_00123414(viewMtx, &self->position, axes);
    self->axes[0] = axes[0];
    self->axes[1] = axes[1];
    self->axes[2] = axes[2];
}
}
