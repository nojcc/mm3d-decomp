/* armcc 5.04 b82 matched TU. */
/* An action of Boss_01 (Odolwa) that zeldaret/mm doesn't have. FUN_00572754, where mm has Boss01_Wait, sets it
 * (0x572954). `self` is mm's `this`.
 * It stops, and while its timer runs and the player's stateFlags3 has 0x100 or 0x200 it only calls FUN_002c70a4 each
 * time unk_2354 reaches 300. Otherwise it goes on to FUN_00335b70 or Boss01_SetupWait, the second time round. */
#include "game/actors/Boss_01/z_boss_01.h"

extern "C" {

void FUN_002c2cec(Boss01* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.5f);

    if ((self->timers[TIMER_CURRENT_ACTION] == 0) || !(player->stateFlags3 & (PLAYER_STATE3_100 | PLAYER_STATE3_200))) {
        if (self->unk_2318 == 0) {
            self->unk_2318 = 1;
        } else if (player->stateFlags3 & (PLAYER_STATE3_2000 | PLAYER_STATE3_1000000)) {
            FUN_00335b70(self, play, 4);
        } else {
            Boss01_SetupWait(self, play, ODOLWA_WAIT_READY);
        }
    } else if (self->unk_2354 >= 300) {
        FUN_002c70a4(self, play, 1);
        self->unk_2354 = 0;
    }

    self->animMorphFrames1 = -2.0f;
    self->animMorphFrames2 = -4.0f;
}
}
