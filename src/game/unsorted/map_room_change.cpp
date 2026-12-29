/* armcc 5.04 b82. */
/* FUN_0018e9f0 (0x18E9F0) is NON_MATCHING: see the comment on it. It is called where mm calls MapDisp_SwapRooms.
 * Written from the game's code. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: the registers of the player's position.
void FUN_0018e9f0(PlayState* play, s32 room, s32 arg2) {
    D_006890F4.index = room;
    FUN_001775cc(play);

    if (arg2 != 0) {
        Player* player = GET_PLAYER(play);
        f32 x;
        f32 z;

        if (player != NULL) {
            x = player->actor.world.pos.x;
            z = player->actor.world.pos.z;
        }

        if (FUN_001909a4(player != NULL, D_006890F4.index, D_006890F4.unk_56, x, z)) {
            D_006890F4.unk_3C = (D_006890F4.unk_34 - D_006890F4.unk_2C) * (1.0f / 30.0f);
            D_006890F4.unk_40 = (D_006890F4.unk_38 - D_006890F4.unk_30) * (1.0f / 30.0f);
            D_006890F4.unk_57 = 30;
        }
    } else {
        FUN_001909a4(false, D_006890F4.index, D_006890F4.unk_56, 0.0f, 0.0f);
        CopyF32(&D_006890F4.unk_2C, &D_006890F4.unk_34);
        CopyF32(&D_006890F4.unk_30, &D_006890F4.unk_38);
        D_006890F4.unk_57 = 0;
    }
}
#endif
}
