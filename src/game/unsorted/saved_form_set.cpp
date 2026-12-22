/* armcc 5.04 b82 matched TU. */
/* FUN_004ed7ec (0x4ED7EC): sets the saved form to Fierce Deity when the player is in another form. FUN_004f7a98
 * (0x4F7A98): sets the saved form to Deku when the player is in another form. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004ed7ec(void* arg0, Player* player) {
    if (player->transformation != PLAYER_FORM_FIERCE_DEITY) {
        gCommonData.save.playerForm = PLAYER_FORM_FIERCE_DEITY;
    }
}

void FUN_004f7a98(void* arg0, Player* player) {
    if (player->transformation != PLAYER_FORM_DEKU) {
        gCommonData.save.playerForm = PLAYER_FORM_DEKU;
    }
}
}
