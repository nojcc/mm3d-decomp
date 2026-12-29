/* armcc 5.04 b82 matched TU. */
/* FUN_003de148 (0x3DE148): swings the actor's offset by its angle, turned as the player faces. Written from the game's
 * code. FUN_0049c7ec stores it as EnElf's unk_26C (0x49CA10). */
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

void FUN_003de148(EnElf* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    self->unk_246 = self->unk_248 * 2;
    self->unk_224.x = Math_SinS(self->unk_248) * self->unk_254;
    self->unk_224.y = Math_SinS(self->unk_246) * self->unk_250;
    self->unk_224.z = -Math_SinS(player->actor.shape.rot.y) * self->unk_224.x;
    self->unk_224.x = Math_CosS(player->actor.shape.rot.y) * self->unk_224.x;
    self->unk_248 += STEP_30FPS(self->unk_24C);
}
}
