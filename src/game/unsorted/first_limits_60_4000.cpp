/* armcc 5.04 b82 matched TU. */
/* FUN_001628b0 (0x1628B0): sets its counts and scales to their first values. Written from the game's code. */
#include "global.h"
#include "unk_7cd980.h"

Unk7CD980Counts::Unk7CD980Counts() {
    unk_00 = 60;
    unk_04 = 4000;
    unk_08 = 100;
    unk_0C = 0.5f;
    unk_10 = 0.4f;
    unk_18 = 0.6f;
    unk_1C = 0.4f;
    unk_20 = 0;
    unk_14 = &D_006A406C;
}
