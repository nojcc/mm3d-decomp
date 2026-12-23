/* armcc 5.04 b82 matched TU. */
/* FUN_002d583c (0x2D583C): as mm's func_80A871E0: starts func_80A87880 when one of two items is shown, and returns what
 * was shown. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Tru/z_en_tru.h"

extern "C" {

s32 FUN_002d583c(Actor* thisx, PlayState* play) {
    EnTru* self = (EnTru*)thisx;
    s32 ret = 0;
    s32 item = FUN_0046870c(play, 0);

    if (item == 35 || item == 36) {
        self->unk_390 = (item == 35) ? 1 : 2;
        self->msgScriptCallback = func_80A87880;
        self->unk_364 = 0;
        ret = 1;
    } else if (item < 0) {
        ret = 3;
    } else if (item > 0) {
        ret = 2;
    }
    return ret;
}
}
