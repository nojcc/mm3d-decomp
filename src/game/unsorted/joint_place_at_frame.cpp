/* armcc 5.04 b82 matched TU. */
/* FUN_002231c0 (0x2231C0): the joint's place at this frame, or at the animation's end. Written from the game's
 * code. */
#include "global.h"
#include "copy_vec3f.h"

struct Unk2231C0Anim {
    char x[16];
    s32 frames;
};
struct Unk2231C0Header {
    char x[32];
    s32 offset;
};
struct Unk2231C0Joint {
    u32 a;
    Unk2231C0Header* h;
};
struct Unk2231C0Place {
    Vec3f pos;
    char x[24];
};
typedef struct Unk2231C0 {
    /* 0x000 */ char unk_000[0x334];
    /* 0x334 */ char unk_334[4];
} Unk2231C0;

extern "C" {

void FUN_002231c0(Unk2231C0* self, Vec3f* pos, s32 i, f32 frame) {
    Unk2231C0Place out;
    Unk2231C0Joint* j = (Unk2231C0Joint*)FUN_0021b430(self->unk_334, i);

    if (frame == -1.0f) {
        frame = ((Unk2231C0Anim*)((char*)j->h + j->h->offset))->frames;
    }
    FUN_002292e4(j, 1, &out, 3, frame);
    CopyVec3f(pos, &out.pos);
}
}
