/* armcc 5.04 b82 matched TU. */
/* FUN_002240f8 (0x2240F8): sets a model's scale. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" {

void FUN_002240f8(Model* self, f32 x, f32 y, f32 z) {
    self->scale.x = x;
    self->scale.y = y;
    self->scale.z = z;
}
}
