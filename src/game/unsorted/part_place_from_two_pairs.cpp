/* armcc 5.04 b82 matched TU. */
/* FUN_0050ded0 (0x50DED0): the place of its part, in hundredths, from one of two pairs. Written from the game's code.
 */
#include "global.h"

struct Unk50DED0Part {
    char p[0x44];
    s32 a[4];
};
struct Unk50DED0Owner {
    char p[0x491];
    u8 wide;
};
struct Unk50DED0 {
    char p[0x288];
    Unk50DED0Owner* owner;
    char p1[4];
    Unk50DED0Part* part;
    char p2[0x358 - 0x294];
    f32 offset;
};

extern "C" {

void FUN_0050ded0(Unk50DED0* self, Vec3f* pos) {
    if (self->owner->wide == 1) {
        pos->x = self->part->a[2] * 0.01f;
        pos->y = self->part->a[3] * 0.01f + self->offset * 100.0f;
    } else {
        pos->x = self->part->a[0] * 0.01f;
        pos->y = self->part->a[1] * 0.01f + self->offset * 100.0f;
    }
    pos->z = 0.0f;
}
}
