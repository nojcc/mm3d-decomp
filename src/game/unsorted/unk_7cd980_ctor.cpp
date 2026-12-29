/* armcc 5.04 b82 matched TU. */
/* Unk7CD980_Ctor (0x179C74): builds its members and clears its last three bytes.
 * FUN_00179b9c (0x179B9C): starts record arg and keeps its number; a negative one only clears unk_1AC,
 * after the call to FUN_001666bc. Written from the
 * game's code. */
#include "global.h"
#include "unk_7cd980.h"
#include "z3Daudio.h"
#include "sdk/sound.h"
#include "sound/command.h"
#include "sound/seq_player_mgr.h"

Unk7CD980::Unk7CD980() {
    unk_1AC = 0;
    unk_1AD = 0;
    unk_1AE = 0;
}

void Unk7CD980::FUN_00179b9c(s32 arg) {
    FUN_001666bc(1, NULL);

    if (arg < 0) {
        unk_1AC = 0;
    } else if (arg < ARRAY_COUNT(records)) {
        unk_000.FUN_0017b1a8(&records[arg]);
        FUN_00193b54(1, this);

        if (!unk_1AC) {
            FUN_001938f0(1, FUN_00183c28, NULL);
            unk_1AC = 1;
        }

        SeqPlayerMgr::Get().FUN_001796e4();
        unk_1AE = arg;
    }
}
