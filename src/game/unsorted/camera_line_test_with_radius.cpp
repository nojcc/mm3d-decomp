/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * FUN_004fd1e0 (0x4FD1E0), after mm's func_800CBC84 without its fourth argument. MM3D's: it takes the play state, and
 * the target and the result apart; the line test is FUN_0051445c, with the radius 10 (0x4FD278); a miss with the floor
 * more than 5 below copies the target into the result and returns 0 (0x4FD2D4 to 0x4FD304), and everything else
 * returns 1. CopyF32 copies a float where the game's bytes copy it through a core register. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 41 words off: the size of the stack frame (0x4FD1F4), and the registers of the vector.
// The result the game fills; its bgId and poly are not where CameraCollision has them.
typedef struct Unk4FD1E0 {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f norm;
    /* 0x18 */ s32 bgId;
    /* 0x1C */ CollisionPoly* poly;
} Unk4FD1E0;

s32 FUN_004fd1e0(PlayState* play, Vec3f* from, Vec3f* toPos, Unk4FD1E0* to) {
    CollisionContext* colCtx = &play->colCtx;
    Vec3f toNewPos;
    Vec3f toPoint;
    Vec3f distNorm;
    // mm's returns the vector by value; here OLib_Vec3fDistNormalize fills distNorm, which is copied.
    Vec3f fromToNorm = *OLib_Vec3fDistNormalize(&distNorm, from, toPos);
    Vec3f sp54;
    s32 floorBgId;

    toPoint.x = toPos->x + fromToNorm.x;
    toPoint.y = toPos->y + fromToNorm.y;
    toPoint.z = toPos->z + fromToNorm.z;

    if (!FUN_0051445c(colCtx, from, &toPoint, &toNewPos, &sp54, &to->poly, true, true, true, -1, &floorBgId, 10.0f)) {
        CopyF32(&toNewPos.x, &toPos->x);
        toNewPos.y = toPos->y;
        CopyF32(&toNewPos.z, &toPos->z);
        toNewPos.y += 5.0f;

        if ((toPos->y - BgCheck_CameraRaycastFloor2(colCtx, &to->poly, &floorBgId, &toNewPos)) > 5.0f) {
            to->norm.x = -fromToNorm.x;
            to->norm.y = -fromToNorm.y;
            to->norm.z = -fromToNorm.z;
            CopyF32(&to->pos.x, &toPos->x);
            CopyF32(&to->pos.y, &toPos->y);
            CopyF32(&to->pos.z, &toPos->z);

            return 0;
        }
    }

    to->bgId = floorBgId;
    to->norm.x = COLPOLY_GET_NORMAL(to->poly->normal.x);
    to->norm.y = COLPOLY_GET_NORMAL(to->poly->normal.y);
    to->norm.z = COLPOLY_GET_NORMAL(to->poly->normal.z);
    to->pos.x = toNewPos.x + to->norm.x;
    to->pos.y = toNewPos.y + to->norm.y;
    to->pos.z = toNewPos.z + to->norm.z;

    return 1;
}
#endif
}
