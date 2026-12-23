/* armcc 5.04 b82 matched TU. */
/* Motion_GetLook (0x2230E8): gives the direction a motion looks in, from the roll's sine and cosine. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk2230E8 {
    /* 0x00 */ char unk_0[0x4];
    /* 0x04 */ Vec3f unk_4;
    /* 0x10 */ char unk_10[0x30];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} Unk2230E8;

extern "C" {

void Motion_GetLook(Unk2230E8* self, Vec3f* look) {
    look->x = -self->unk_4.x * self->unk_44;
    look->y = -self->unk_4.y * self->unk_40;
    look->z = -self->unk_4.z;
}
}
