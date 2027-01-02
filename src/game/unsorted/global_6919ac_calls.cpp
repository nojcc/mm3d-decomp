/* armcc 5.04 b82 matched TU. */
/* FUN_001f4e0c, FUN_001f4e1c and FUN_0043a8d4 (0x1F4E0C, 0x1F4E1C, 0x43A8D4): call the functions at +0xC, +8 and
 * +4 of D_006919AC with their two arguments. Written from the game's code. */
#include "global.h"
#include "unk_6919ac.h"

extern "C" {

void FUN_001f4e0c(Actor* thisx, PlayState* play) {
    D_006919AC.unk_C(thisx, play);
}

void FUN_001f4e1c(Actor* thisx, PlayState* play) {
    D_006919AC.unk_8(thisx, play);
}

void FUN_0043a8d4(Actor* thisx, PlayState* play) {
    D_006919AC.unk_4(thisx, play);
}
}
