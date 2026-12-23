/* armcc 5.04 b82 matched TU. */
/* FUN_002138a0 (0x2138A0): places the player's shield quad by the limb's matrix and sets it as AC and AT. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_002138a0(PlayState* play, Player* player, ColliderQuad* collider, MtxF* mtx, Vec3f* shape) {
    if ((player->stateFlags1 & 0x400000) && !(player->lookFlags & 0x20000)) {
        Vec3f quad[4];

        player->unk_C28 = D_006919C6[(s8)player->currentShield];
        FUN_00224540(&quad[0], mtx, &shape[0]);
        FUN_00224540(&quad[1], mtx, &shape[1]);
        FUN_00224540(&quad[2], mtx, &shape[2]);
        FUN_00224540(&quad[3], mtx, &shape[3]);
        Collider_SetQuadVertices(collider, &quad[0], &quad[1], &quad[2], &quad[3]);
        CollisionCheck_SetAC(play, &play->colChkCtx, &collider->base);
        CollisionCheck_SetAT(play, &play->colChkCtx, &collider->base);
    }
}
}
