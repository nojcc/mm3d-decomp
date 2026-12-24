/* armcc 5.04 b82 matched TU. */
/* FUN_0023d728 (0x23D728): calls FUN_001d2ec8 with a callback chosen by the player's state. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_0023d728(Player* player, void* arg1) {
    void* func;

    if (FUN_0022af58((char*)player) != 0) {
        func = (void*)FUN_001dd828;
    } else if (FUN_0022b62c(player) != 0) {
        func = (void*)FUN_00203500;
    } else {
        func = (void*)FUN_001fc924;
    }
    FUN_001d2ec8(arg1, player, func, 1);
}
}
