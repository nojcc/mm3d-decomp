/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.c.
 * EnJgameTsn_PlayerOnIsland, with EnJgameTsn_PlayerSideOfLine inlined. MM3D subtracts the products and tests the result
 * with 0 (0x49E180 to 0x49E190), where mm compares them. */
#include "game/actors/En_Jgame_Tsn/z_en_jgame_tsn.h"

extern "C" {

#ifdef NON_MATCHING
// 45 words off: the registers, and the order of the first loads (0x49E10C).
static s32 EnJgameTsn_PlayerSideOfLine(Vec2f currentPointDiff, Vec2f nextPointDiff) {
    s32 side;

    if (((currentPointDiff.x * nextPointDiff.z) - (nextPointDiff.x * currentPointDiff.z)) > 0.0f) {
        side = 1;
    } else {
        side = -1;
    }
    return side;
}

s32 EnJgameTsn_PlayerOnIsland(PlayState* play, EnJgameTsnIslandBounds* island) {
    s32 nextPointIndex = 1;
    s32 side;
    Player* player = GET_PLAYER(play);
    Vec2f currentPointDiff;
    Vec2f nextPointDiff;
    s32 playerIsHere = true;
    s32 pad;
    s32 currentPointIndex = 0;
    f32 playerZ = player->actor.world.pos.z;
    f32 playerX = player->actor.world.pos.x;

    currentPointDiff.x = island->points[0].z - playerZ;
    currentPointDiff.z = island->points[0].x - playerX;
    nextPointDiff.x = island->points[1].z - playerZ;
    nextPointDiff.z = island->points[1].x - playerX;

    side = EnJgameTsn_PlayerSideOfLine(currentPointDiff, nextPointDiff);

    while (nextPointIndex != 0) {
        currentPointIndex++;
        if (nextPointIndex < (island->count - 1)) {
            nextPointIndex++;
        } else {
            nextPointIndex = 0;
        }

        currentPointDiff.x = island->points[currentPointIndex].z - playerZ;
        currentPointDiff.z = island->points[currentPointIndex].x - playerX;
        nextPointDiff.x = island->points[nextPointIndex].z - playerZ;
        nextPointDiff.z = island->points[nextPointIndex].x - playerX;

        if (EnJgameTsn_PlayerSideOfLine(currentPointDiff, nextPointDiff) != side) {
            playerIsHere = false;
            break;
        }
    }

    return playerIsHere;
}
#endif
}
