/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c: Player_GetExchangeItemAction (0x41A428), unchanged. Its own unit, at its own place in the
 * game's code. */
#include "global.h"

extern "C" s32 Player_GetExchangeItemAction(PlayState* play) {
    Player* player = GET_PLAYER(play);

    return player->exchangeItemAction;
}
