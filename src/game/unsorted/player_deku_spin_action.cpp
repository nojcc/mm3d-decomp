/* FUN_00222514 (0x222514): whether the player's action function is Player_Action_95 (0x200764), mm's Deku spin
 * action (src/overlays/actors/ovl_player_actor/z_player.c at zeldaret/mm commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, which tests it inline). MM3D's own helper (callers 0x20CD94 and
 * 0x2901DC). */
#include "global.h"

extern "C" void Player_Action_95(Player* self, PlayState* play);

extern "C" bool FUN_00222514(Player* player) {
    return player->actionFunc == Player_Action_95;
}
