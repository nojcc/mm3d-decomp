/* armcc 5.04 b82 matched TU. */
/* FUN_00311348 (0x311348): moves the byte at +0x883C two towards the one at +0x883D every sixteen frames. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_00311348(void* self, PlayState* play) {
    if (play->unk_883C < play->unk_883D) {
        if (!(play->frames & 0xF)) {
            play->unk_883C += 2;
        }
    } else if (play->unk_883C > play->unk_883D) {
        if (!(play->frames & 0xF)) {
            play->unk_883C -= 2;
        }
    }
    FUN_00311394(self, play);
}
}
