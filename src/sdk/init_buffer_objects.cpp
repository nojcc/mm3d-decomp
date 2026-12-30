/* RVCT 4.1 b1049 matched TU. */
/* FUN_001282c8 (0x1282C8): sets up the graphics library's buffer objects in state; -1, with state freed, when what they
 * share can't be allocated. The result is kept in a variable, as the setup before it keeps its own (0x128114: 0x128118,
 * 0x1281B0, 0x1281D0). Written from the game's code. */
#include "global.h"
#include "unk_6a3dd0.h"
#include "z3Dgfx.h"

extern "C" {

s32 FUN_001282c8(Unk6A3DD0* state) {
    s32 result;

    D_006A3DD0.state = state;
    memset(state, 0, sizeof(Unk6A3DD0));
    D_006A3DD0.state->unk_800 = FUN_00149458();
    if (D_006A3DD0.state->unk_800 != NULL) {
        D_006A3DD0.nextName = 1;
        result = 0;
    } else {
        if (D_006A3DB4 != NULL) {
            D_006A3DB4(0x10000, 0x100, 0, D_006A3DD0.state);
        }
        D_006A3DD0.state = NULL;
        result = -1;
    }
    return result;
}
}
