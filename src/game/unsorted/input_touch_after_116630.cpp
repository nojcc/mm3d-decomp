/* armcc 5.04 b82 matched TU. */
/* FUN_00107228 (0x107228): calls FUN_00116630 on D_00729000 with +0x28 and 0, then Input_ReadTouch on itself. Written
 * from the game's code. */
#include "global.h"

extern "C" {

extern char D_00729000;
void FUN_00116630(void* a, void* b, s32 c); // 0x116630
void Input_ReadTouch(u8* self);             // 0x11618C

void FUN_00107228(u8* self) {
    FUN_00116630(&D_00729000, self + 0x28, 0);
    Input_ReadTouch(self);
}
}
