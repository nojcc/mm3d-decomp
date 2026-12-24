/* armcc 5.04 b82 matched TU. */
/* FUN_004f01b0 (0x4F01B0): whether the line hits the sphere at +0x50, while it is on. Written from the game's
 * code. */
#include "global.h"

struct Unk4F01B0Line : Linef {
    void SetA(f32 x, f32 y, f32 z) {
        a.x = x;
        a.y = y;
        a.z = z;
    }
};
typedef struct Unk4F01B0 {
    /* 0x00 */ char unk_00[0x2F];
    /* 0x2F */ u8 flags;
    /* 0x30 */ char unk_30[0x20];
    /* 0x50 */ Spheref sphere;
} Unk4F01B0;

extern "C" {

s32 FUN_004f01b0(void* a, void* b, Unk4F01B0* self, Vec3f* from, Vec3f* to) {
    Unk4F01B0Line line;

    if (!(self->flags & 1)) {
        return 0;
    }
    line.SetA(from->x, from->y, from->z);
    line.b = *to;
    return Math3D_LineVsSph(&self->sphere, &line) != 0;
}
}
