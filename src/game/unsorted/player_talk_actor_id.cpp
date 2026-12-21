/* armcc 5.04 b82 matched TU. */
/* FUN_0059c4d8 (0x59C4D8): stores the given actor id at Player+0x12AEA when it holds -1 (EnKitan_Talk, EnCow_Idle).
 * FUN_0059c4f0 (0x59C4F0): resets the actor id at Player+0x12AEA to -1 when it is the given one (EnCow, EnKitan and
 * EnPst call it when their talk ends). Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_0059c4d8(Player* player, s16 actorId) {
    if (player->unk_12AEA == -1) {
        player->unk_12AEA = actorId;
    }
}

void FUN_0059c4f0(Player* player, s16 actorId) {
    if (player->unk_12AEA == actorId) {
        player->unk_12AEA = -1;
    }
}
}
