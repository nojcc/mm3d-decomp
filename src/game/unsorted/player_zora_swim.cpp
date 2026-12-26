/* FUN_00200494 (0x200494): whether the player has mm's PLAYER_STATE3_8000 (the Zora's fast swim) set, or plays
 * animation 0x2CB as Zora Link (0x1F2E64 and 0x204430 call it). MM3D's own helper: zeldaret/mm (commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69) tests the flag inline, as in src/code/z_player_lib.c. */
#include "global.h"

#define PLAYER_STATE3_8000 (1 << 15)

extern "C" bool FUN_00200494(Player* player) {
    if ((player->stateFlags3 & PLAYER_STATE3_8000) ||
        ((player->skelAnime.unk_3C.animation == (AnimationHeader*)0x2CB) &&
         (player->transformation == PLAYER_FORM_ZORA))) {
        return true;
    }
    return false;
}
