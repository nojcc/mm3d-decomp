/* armcc 5.04 b82 matched TU. */
/* FUN_001dd020 (0x1DD020): shows a frame of the layout's animation "number". Written from the game's code. */
#include "global.h"

typedef struct Unk1DD020 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ void* player;
} Unk1DD020;

extern "C" {

void FUN_001dd020(Unk1DD020* self, s32 frame) {
    UiAnimPlayer_SetAnim(self->player, UiLayout_FindAnim(self, "number"));
    UiAnimPlayer_SetFrame(self->player, frame);
}
}
