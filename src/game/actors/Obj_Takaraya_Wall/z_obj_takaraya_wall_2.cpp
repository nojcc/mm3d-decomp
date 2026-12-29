/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Takaraya_Wall/z_obj_takaraya_wall.c.
 * ObjTakarayaWall_CanCarvePath. MM3D keeps sTakarayaWallHeights in the play state, which is an argument (0x4F8388). */
#include "game/actors/Obj_Takaraya_Wall/z_obj_takaraya_wall.h"

extern "C" {

#ifdef NON_MATCHING
// About 64 words off: the game changes the row and the column in place, so its registers differ (0x4F8328).
#define TAKARAYA_WALL_ROWS 11
#define TAKARAYA_WALL_COLUMNS 8

static s32 ObjTakarayaWall_IsCellOpen(PlayState* play, s32 row, s32 column) {
    if ((row < 0) || (row >= TAKARAYA_WALL_ROWS) || (column < 0) || (column >= TAKARAYA_WALL_COLUMNS) ||
        (play->sTakarayaWallHeights[row][column] == 0.0f)) {
        return false;
    }

    return true;
}

s32 ObjTakarayaWall_CanCarvePath(PlayState* play, s32 row, s32 column, TakarayaWallDirection direction) {
    s32 adjacentSpaceRow;
    s32 adjacentSpaceColumn;
    s32 row1;
    s32 column1;
    s32 row2;
    s32 column2;
    s32 row3;
    s32 column3;

    if ((direction == TAKARAYA_WALL_DIRECTION_FRONT) || (direction == TAKARAYA_WALL_DIRECTION_BACK)) {
        if (direction == TAKARAYA_WALL_DIRECTION_BACK) {
            adjacentSpaceRow = row - 1;
            row3 = row - 2;
        } else {
            adjacentSpaceRow = row + 1;
            row3 = row + 2;
        }
        adjacentSpaceColumn = column;
        column3 = column;
        row1 = adjacentSpaceRow;
        column1 = column + 1;
        row2 = adjacentSpaceRow;
        column2 = column - 1;
    } else {
        if (direction == TAKARAYA_WALL_DIRECTION_RIGHT) {
            adjacentSpaceColumn = column - 1;
            column3 = column - 2;
        } else {
            adjacentSpaceColumn = column + 1;
            column3 = column + 2;
        }
        adjacentSpaceRow = row;
        row3 = row;
        row1 = row + 1;
        column1 = adjacentSpaceColumn;
        row2 = row - 1;
        column2 = adjacentSpaceColumn;
    }

    if ((adjacentSpaceRow < 0) || (adjacentSpaceRow >= TAKARAYA_WALL_ROWS) || (adjacentSpaceColumn < 0) ||
        (adjacentSpaceColumn >= TAKARAYA_WALL_COLUMNS) ||
        (play->sTakarayaWallHeights[adjacentSpaceRow][adjacentSpaceColumn] == -10.0f) ||
        ObjTakarayaWall_IsCellOpen(play, row1, column1) || ObjTakarayaWall_IsCellOpen(play, row2, column2) ||
        ObjTakarayaWall_IsCellOpen(play, row3, column3)) {
        return false;
    }

    return true;
}
#endif
}
