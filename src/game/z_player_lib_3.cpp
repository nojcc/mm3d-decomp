/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_player_lib.c: func_801240DC (0x1E2E6C), with Player_IsHoldingHookshot static and inlined, and
 * Player_HasMirrorShieldEquipped (0x41335C), and mm's Player_IsGoronOrDeku as FUN_00231204 (two more game copies share
 * its bytes), out of line (z_player_lib.cpp has a static copy that its caller inlines), and Player_ReleaseLockOn
 * (0x1FEDB8), and Player_SetBButtonAmmo (0x347B40). Bodies unchanged. */
#include "global.h"

extern "C" {

static bool Player_IsHoldingHookshot(Player* player) {
    return player->heldItemAction == PLAYER_IA_HOOKSHOT;
}

bool FUN_00231204(Player* player) {
    return (player->transformation == PLAYER_FORM_GORON) || (player->transformation == PLAYER_FORM_DEKU);
}

bool Player_HasMirrorShieldEquipped(PlayState* play) {
    Player* player = GET_PLAYER(play);

    return (player->transformation == PLAYER_FORM_HUMAN) && (player->currentShield == PLAYER_SHIELD_MIRROR_SHIELD);
}

bool func_801240DC(Player* player) {
    return Player_IsHoldingHookshot(player) && (player->heldActor == NULL);
}

void Player_ReleaseLockOn(Player* player) {
    player->focusActor = NULL;
    player->stateFlags2 &= ~PLAYER_STATE2_LOCK_ON_WITH_SWITCH;
}

s32 Player_SetBButtonAmmo(PlayState* play, s32 ammo) {
    play->bButtonAmmoPlusOne = ammo + 1;

    return 1;
}
}
