/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elf/z_en_elf.c. `this` is `self`.
 * FUN_003de148 (0x3DE148), mm's func_8088D504: swings the actor's offset by its angle, turned as the player faces. MM3D
 * turns the angle by STEP_30FPS of its speed (0x3DE1D8 to 0x3DE204). FUN_0049c7ec stores it as EnElf's unk_26C
 * (0x49CA10). */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

void FUN_003de148(EnElf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    self->unk_246 = (self->unk_248 * 2) & 0xFFFF;
    self->unk_224.x = Math_SinS(self->unk_248) * self->unk_254;
    self->unk_224.y = Math_SinS(self->unk_246) * self->unk_250;
    self->unk_224.z = -Math_SinS(player->actor.shape.rot.y) * self->unk_224.x;
    self->unk_224.x = Math_CosS(player->actor.shape.rot.y) * self->unk_224.x;
    self->unk_248 += STEP_30FPS(self->unk_24C);
}
}
