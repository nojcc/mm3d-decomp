/* armcc 5.04 b82 matched TU. */
/* FUN_001b6b2c (0x1B6B2C): shows a frame of the animation at +0x17C on the player at +0x174. FUN_001d74f4 (0x1D74F4):
 * takes the animations off the players at +0x170, +0x174 and +0x178. Written from the game's code; no assert string
 * names the file.
 * FUN_001582d8 (0x1582D8): shows a color on the player at +0x178. */
#include "global.h"
#include "grezzo/class_0063cd18.h"

typedef struct Unk1B6B2C {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ UiAnimPlayer* player;
    /* 0x178 */ UiAnimPlayer* colorPlayer; // its frame is the color
    /* 0x17C */ void* anim;
} Unk1B6B2C;

extern "C" {

void FUN_001b6b2c(Unk1B6B2C* self, s32 frame) {
    FUN_00191e88(self->player, self->anim, frame);
}

void FUN_001d74f4(Unk63CD18* self) {
    FUN_00191e88((UiAnimPlayer*)self->players[0], NULL, 0.0f);
    FUN_00191e88((UiAnimPlayer*)self->players[2], NULL, 0.0f);
    FUN_00191e88((UiAnimPlayer*)self->players[1], NULL, 0.0f);
}

void FUN_001582d8(Unk1B6B2C* digit, u8 color) {
    UiAnimPlayer_SetFrame(digit->colorPlayer, color);
}
}
