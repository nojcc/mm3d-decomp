/* armcc 5.04 b82 matched TU. */
/* FUN_003f0584 (0x3F0584) and Player_UpperAction_16 (0x23DA58), from zeldaret/mm (https://github.com/zeldaret/mm,
 * CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_003f0584 is slot 17 of D_0068F854 (mm's sItemActionUpdateFuncs), where mm has Player_UpperAction_11, and has its
 * body. Player_UpperAction_16 has it inlined. MM3D's difference there: after setting FUN_00224718 (mm's
 * Player_UpperAction_0) as the upper action it stores -1.0f to skelAnimeUpperBlendWeight (0x23DB14). mm's
 * skelAnimeUpper is at +0x3D4 of MM3D's Player. */
#include "global.h"

extern "C" {

bool FUN_003f0584(Player* player, PlayState* play) {
    if (FUN_00236bb0(play, player)) {
        return true;
    }
    if (player->stateFlags1 & 0x02000000) {
        FUN_001f15a0(play, player, FUN_0023121c);
    } else if (FUN_0022c024(player, play)) {
        return true;
    }
    return false;
}

// mm's Player_UpperAction_16.
s32 Player_UpperAction_16(Player* self, PlayState* play) {
    if (!FUN_003f0584(self, play) && PlayerAnimation_Update(play, &self->skelAnimeUpper)) {
        if (self->stateFlags1 & PLAYER_STATE1_ZORA_BOOMERANG_THROWN) {
            FUN_001f15a0(play, self, FUN_0023121c);
            self->unk_ACC = 0;
        } else {
            FUN_001f15a0(play, self, FUN_00224718);
            self->skelAnimeUpperBlendWeight = -1.0f;
        }
    }
    return true;
}
}
