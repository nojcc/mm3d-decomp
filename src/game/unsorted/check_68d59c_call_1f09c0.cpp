/* armcc 5.04 b82 matched TU. */
/* FUN_0041a34c (0x41A34C): calls FUN_001f09c0 when the player is a Zora whose upper body isn't busy, and returns 0.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001f09c0(Player* self, PlayState* play); // 0x1F09C0

s32 FUN_0041a34c(Player* self, PlayState* play) {
    if (D_0068D59C.upperBodyIsBusy == 0 && self->transformation == PLAYER_FORM_ZORA) {
        FUN_001f09c0(self, play);
    }
    return 0;
}
}
