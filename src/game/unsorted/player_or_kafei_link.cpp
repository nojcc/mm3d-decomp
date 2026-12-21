/* armcc 5.04 b82 matched TU. */
/* FUN_002f3c4c: the player actor, or when that is Kafei (ACTOR_EN_TEST3, a player of his own) the Player his link
 * field points to (EnTest3 +0x12CD0, mm's link). Grezzo's, with no zeldaret counterpart; called from actors
 * (0x25839C, 0x283910, 0x353E54 twice). Written from the game's code; no assert string names the file. */
#include "global.h"
#include "game/actors/En_Test3/z_en_test3.h"

extern "C" Player* FUN_002f3c4c(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->actor.id == ACTOR_EN_TEST3) {
        return ((EnTest3*)player)->link;
    }
    return player;
}
