/* armcc 5.04 b82 matched TU. */
/* FUN_0040e4cc (0x40E4CC): swings the actor's offset by its two angles, each of which turns at its own speed.
 * FUN_0043d6e4 (0x43D6E4): moves the actor's offset around a ring by its two angles, each of which turns at its own
 * speed. Written from the game's code. FUN_0049c7ec stores both as EnElf's unk_26C. */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

void FUN_0040e4cc(EnElf* self, PlayState* play) {
    self->unk_224.x = Math_SinS(self->unk_248) * self->unk_254;
    self->unk_224.y = Math_SinS(self->unk_246) * self->unk_250;
    self->unk_224.z = Math_CosS(self->unk_248) * self->unk_254;
    self->unk_248 += STEP_30FPS(self->unk_24C);
    self->unk_246 += STEP_30FPS(self->unk_24A);
}

void FUN_0043d6e4(EnElf* self, PlayState* play) {
    f32 radius = self->unk_254 + Math_CosS(self->unk_246) * self->unk_250;
    self->unk_224.x = Math_SinS(self->unk_248) * radius;
    self->unk_224.y = 0.0f;
    self->unk_224.z = Math_CosS(self->unk_248) * radius;
    self->unk_248 += STEP_30FPS(self->unk_24C);
    self->unk_246 += STEP_30FPS(self->unk_24A);
}
}
