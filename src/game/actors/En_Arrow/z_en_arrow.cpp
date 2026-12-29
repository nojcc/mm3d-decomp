/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Arrow/z_en_arrow.c.
 * FUN_0025a198 is mm's func_8088B6B0: 0x318680 compares the action with it where mm does. MM3D's differences: in
 * water it does not call FUN_003184f4, mm's func_8088AA98 (0x25A1C0); out of it, it calls FUN_002b42b4 first, and with
 * unk_262 set it ends instead (0x25A1D8). To end, it sets the action FUN_001efc54 and calls it (0x25A1E4, 0x25A22C)
 * where mm calls Actor_Kill. FUN_001efc54 (0x1EFC54) kills the actor unless the player is busy. Written from the game's
 * code. */
#include "game/actors/En_Arrow/z_en_arrow.h"

extern "C" {

void FUN_001efc54(EnArrow* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & (PLAYER_STATE1_TALKING | PLAYER_STATE1_DEAD | PLAYER_STATE1_200 | PLAYER_STATE1_400 |
                                 PLAYER_STATE1_10000000 | PLAYER_STATE1_20000000))) {
        Actor_Kill(&self->actor);
    }
}

void FUN_0025a198(EnArrow* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Actor_MoveWithGravity(&self->actor);

    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        FUN_002b42b4(self, play);

        if (self->unk_262) {
            self->actionFunc = FUN_001efc54;
            FUN_001efc54(self, play);
        } else {
            FUN_003184f4(self, play);
        }
    }

    if (DECR(self->unk_260) == 0) {
        self->actionFunc = FUN_001efc54;
        FUN_001efc54(self, play);
    }
}
}
