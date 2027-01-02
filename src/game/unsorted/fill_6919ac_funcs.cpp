/* armcc 5.04 b82 matched TU. */
/* FUN_001f45dc (0x1F45DC): fills the four function words of D_006919AC with FUN_001f5c78, FUN_001f6fdc, FUN_001f9c70
 * and FUN_001f8e28, then calls the first with its two arguments. Written from the game's code. */
#include "global.h"
#include "unk_6919ac.h"

extern "C" {

void FUN_001f5c78(Actor* thisx, PlayState* play); // 0x1F5C78
void FUN_001f6fdc(Actor* thisx, PlayState* play); // 0x1F6FDC
void FUN_001f9c70(Actor* thisx, PlayState* play); // 0x1F9C70

void FUN_001f45dc(Actor* thisx, PlayState* play) {
    D_006919AC.unk_0 = FUN_001f5c78;
    D_006919AC.unk_4 = FUN_001f6fdc;
    D_006919AC.unk_8 = FUN_001f9c70;
    D_006919AC.unk_C = FUN_001f8e28;
    FUN_001f5c78(thisx, play);
}
}
