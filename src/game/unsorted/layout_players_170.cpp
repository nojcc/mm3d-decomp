/* armcc 5.04 b82 matched TU. */
/* FUN_001b6b2c (0x1B6B2C): shows a frame of the first animation of the class at vtable 0x63C288 on its first player.
 * FUN_001d74f4 (0x1D74F4): takes the animations off the players at +0x170, +0x174 and +0x178. Written from the game's
 * code; no assert string names the file.
 * FUN_001582d8 (0x1582D8): shows a color on the second player of the class at vtable 0x63C288: its frame is the
 * color. */
#include "global.h"
#include "grezzo/class_0063c288.h"
#include "grezzo/class_0063cd18.h"

extern "C" {

void FUN_001b6b2c(Unk63C288* self, s32 frame) {
    FUN_00191e88(self->players[0], self->unk_17C[0], frame);
}

void FUN_001d74f4(Unk63CD18* self) {
    FUN_00191e88((UiAnimPlayer*)self->players[0], NULL, 0.0f);
    FUN_00191e88((UiAnimPlayer*)self->players[2], NULL, 0.0f);
    FUN_00191e88((UiAnimPlayer*)self->players[1], NULL, 0.0f);
}

void FUN_001582d8(Unk63C288* digit, u8 color) {
    UiAnimPlayer_SetFrame(digit->players[1], color);
}
}
