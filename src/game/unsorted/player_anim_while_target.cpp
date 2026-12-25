/* armcc 5.04 b82 matched TU. */
/* FUN_0020d880 (0x20D880): updates the player's animation while the actor is locked on. Written from the game's
 * code. */
#include "global.h"

struct Unk374008S {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual s32 Update(PlayState* play);
};

extern "C" {

void FUN_0020d880(Player* player, PlayState* play) {
    FUN_002112a0(player, play);
    if (((Unk374008S*)&player->skelAnime)->Update(play) && GET_PLAYER(play) == player) {
        FUN_0021f044(play, player);
    }
    func_8084748C(player, &player->speedXZ, player->actor.shape.rot.y, 0.0f);
}
}
