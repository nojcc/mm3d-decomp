/* armcc 5.04 b82 matched TU. */
/* FUN_0022dd70: maps a player animation id through the table for the player's Giant's Mask or Player.unk_12051
 * (include/grezzo/player_skel_anime.h); an id with bit 31 set, or a skeleton with no player, is returned as it is.
 * Written from the game's code; no assert string names the file. */
#include "global.h"
#include "grezzo/player_skel_anime.h"

extern "C" {

u32 FUN_0022dd70(PlayerSkelAnime* skelAnime, u32 animId) {
    Player* player = skelAnime->player;
    u32* table;

    if (!(animId & 0x80000000) && (player != NULL)) {
        table = D_00650328;
        if (player->currentMask == PLAYER_MASK_GIANT) {
            table = D_00655290;
        } else {
            switch (player->unk_12051) {
                case 1:
                    table = D_00652ADC;
                    break;
                case 2:
                    table = D_00653818;
                    break;
                case 3:
                    table = D_00651DA0;
                    break;
                case 4:
                    table = D_00651064;
                    break;
                case 5:
                    table = D_00654554;
                    break;
            }
        }
        animId = table[animId];
    }
    return animId;
}
}
