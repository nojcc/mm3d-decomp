/* armcc 5.04 b82 matched TU. */
/* FUN_0060f82c (0x60F82C): a vector at a frame: tracks 24 to 26 of its animation (or the vector at +0xC0 where it has
 * none) plus tracks 27 to 29 (or the vector at +0xCC, passed through FUN_0060faa8). Its caller is 0x5DCB2C; the class
 * is not known. Written from the game's code; no assert string names the file. */
#include "global.h"

typedef struct Unk60F82C {
    /* 0x000 */ char unk_000[0xC0];
    /* 0x0C0 */ Vec3f unk_0C0;
    /* 0x0CC */ Vec3f unk_0CC;
    /* 0x0D8 */ char unk_0D8[0x74];
    /* 0x14C */ void* unk_14C; // the animation's tracks
} Unk60F82C;

extern "C" {

// 0x60FC88: a track of the animation at a frame, or value where it has none.
f32 FUN_0060fc88(void** tracks, s32 track, f32 frame, f32 value);
f32 FUN_0060faa8(Unk60F82C* self, f32 range); // 0x60FAA8: a random number from -range / 2 to range / 2

void FUN_0060f82c(Unk60F82C* self, Vec3f* out, f32 frame) {
    out->x = FUN_0060fc88(&self->unk_14C, 24, frame, self->unk_0C0.x);
    out->y = FUN_0060fc88(&self->unk_14C, 25, frame, self->unk_0C0.y);
    out->z = FUN_0060fc88(&self->unk_14C, 26, frame, self->unk_0C0.z);
    out->x += FUN_0060fc88(&self->unk_14C, 27, frame, FUN_0060faa8(self, self->unk_0CC.x));
    out->y += FUN_0060fc88(&self->unk_14C, 28, frame, FUN_0060faa8(self, self->unk_0CC.y));
    out->z += FUN_0060fc88(&self->unk_14C, 29, frame, FUN_0060faa8(self, self->unk_0CC.z));
}
}
