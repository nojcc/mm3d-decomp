/* armcc 5.04 b82 matched TU. */
/* FUN_0041ae70 (0x41AE70): resets magic, then frees the model slot at +0x218. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_0041ae70(u8* self, PlayState* play) {
    Magic_Reset(play);
    FUN_004d196c(self, self + 0x218, NULL);
}
}
