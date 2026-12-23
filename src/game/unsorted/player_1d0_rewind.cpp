/* armcc 5.04 b82 matched TU. */
/* FUN_005f6b70 (0x5F6B70): sets the player at +0x1D0 to frame 0 and passes it to FUN_001c1184. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5F6B70 {
    /* 0x000 */ char unk_0[0x1D0];
    /* 0x1D0 */ struct Unk1C1184* player;
} Unk5F6B70;

extern "C" {

void FUN_005f6b70(Unk5F6B70* self) {
    UiAnimPlayer_SetFrame(self->player, 0.0f);
    FUN_001c1184(self->player);
}
}
