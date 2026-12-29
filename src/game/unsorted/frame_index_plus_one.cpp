/* armcc 5.04 b82 matched TU. */
/* FUN_005f6b54 (0x5F6B54): sets the frame of the player at +0x1C4 to one more than its argument. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5F6B54 {
    /* 0x000 */ char unk_0[0x1C4];
    /* 0x1C4 */ UiAnimPlayer* player;
} Unk5F6B54;

extern "C" {

void FUN_005f6b54(Unk5F6B54* self, u32 index) {
    UiAnimPlayer_SetFrame(self->player, (f32)index + 1.0f);
}
}
