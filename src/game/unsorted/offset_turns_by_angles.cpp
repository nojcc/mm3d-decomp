/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c. `this` is `self`.
 * FUN_0040e4cc (0x40E4CC), mm's func_8088D3EC: swings the actor's offset by its two angles.
 * FUN_0043d6e4 (0x43D6E4), mm's func_8088D470: moves the actor's offset around a ring by its two angles.
 * MM3D turns each angle by STEP_30FPS of its speed (0x40E530 to 0x40E590, 0x43D74C to 0x43D7AC). FUN_0049c7ec stores
 * both as EnElf's unk_26C. */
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
    f32 xzScale = (Math_CosS(self->unk_246) * self->unk_250) + self->unk_254;

    self->unk_224.x = Math_SinS(self->unk_248) * xzScale;
    self->unk_224.y = 0.0f;
    self->unk_224.z = Math_CosS(self->unk_248) * xzScale;

    self->unk_248 += STEP_30FPS(self->unk_24C);
    self->unk_246 += STEP_30FPS(self->unk_24A);
}
}
