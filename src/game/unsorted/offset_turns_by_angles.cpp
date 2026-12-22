/* armcc 5.04 b82 matched TU. */
/* FUN_0040e4cc (0x40E4CC): swings the actor's offset by its two angles, each of which turns at its own speed.
 * FUN_0043d6e4 (0x43D6E4): moves the actor's offset around a ring by its two angles, each of which turns at its own
 * speed. Written from the game's code. */
#include "global.h"

struct Unk40E4CC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3B8];
    /* 0x5B0 */ Vec3f offset;
    /* 0x5BC */ char unk_5BC[0x16];
    /* 0x5D2 */ s16 unk_5D2;
    /* 0x5D4 */ s16 unk_5D4;
    /* 0x5D6 */ s16 unk_5D6;
    /* 0x5D8 */ s16 unk_5D8;
    /* 0x5DA */ char unk_5DA[2];
    /* 0x5DC */ f32 unk_5DC;
    /* 0x5E0 */ f32 unk_5E0;
}; // size = 0x5E4

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

void FUN_0040e4cc(Unk40E4CC* self) {
    self->offset.x = Math_SinS(self->unk_5D4) * self->unk_5E0;
    self->offset.y = Math_SinS(self->unk_5D2) * self->unk_5DC;
    self->offset.z = Math_CosS(self->unk_5D4) * self->unk_5E0;
    self->unk_5D4 += STEP_30FPS(self->unk_5D8);
    self->unk_5D2 += STEP_30FPS(self->unk_5D6);
}

void FUN_0043d6e4(Unk40E4CC* self) {
    f32 radius = self->unk_5E0 + Math_CosS(self->unk_5D2) * self->unk_5DC;
    self->offset.x = Math_SinS(self->unk_5D4) * radius;
    self->offset.y = 0.0f;
    self->offset.z = Math_CosS(self->unk_5D4) * radius;
    self->unk_5D4 += STEP_30FPS(self->unk_5D8);
    self->unk_5D2 += STEP_30FPS(self->unk_5D6);
}
}
