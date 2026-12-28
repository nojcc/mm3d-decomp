/* armcc 5.04 b82 matched TU. */
/* FUN_004f7144 (0x4F7144): sets a skeleton's play speed. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004f7144(SkelAnime* skelAnime, f32 playSpeed) {
    skelAnime->unk_3C.playSpeed = playSpeed;
}
}
