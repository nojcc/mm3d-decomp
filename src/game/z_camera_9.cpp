/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * func_800CC260 is NON_MATCHING: see the comment on it. */
#include "copy_vec3f.h"
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// Camera_CheckOOB and func_800CBC30 are inlined. playerFocus is unused in mm too. About 70 words off: the game's stack
// frame is 24 bytes larger (0x5453E0).
s16 D_801B9E18[] = { 2730, -2730, 5461, -5461, 10922, -10922, 16383, -16383, 21845, -21845, 27306, -27306, 32767, 0 };
s16 D_801B9E34[] = { 0, 710, 1420, 0, 0, -710, 0, 2130, 0, 0, 2840, 710, -1420, 0 };

static s32 func_800CBC30(Camera* camera, f32 waterYMax, f32 waterYMin) {
    if ((camera->focalActorFloorHeight != camera->waterYPos) && (camera->waterYPos < waterYMax) &&
        (camera->waterYPos > waterYMin)) {
        return true;
    } else {
        return false;
    }
}

static s32 Camera_CheckOOB(Camera* camera, Vec3f* from, Vec3f* to) {
    Vec3f intersect;
    s32 bgId;
    CollisionPoly* poly;
    CollisionContext* colCtx = &camera->play->colCtx;

    poly = NULL;
    if (BgCheck_CameraLineTest1(colCtx, from, to, &intersect, &poly, true, true, true, 0, &bgId) &&
        (FUN_0040ce5c(poly, from) < 0.0f)) {
        return true;
    }

    return false;
}

s16 func_800CC260(Camera* camera, Vec3f* arg1, Vec3f* arg2, VecGeo* arg3, Actor** exclusions, s16 numExclusions) {
    VecGeo sp90;
    s32 ret;
    s32 angleCount;
    f32 rand;
    PosRot playerFocus;
    Vec3f sp64;
    Vec3f sp30;
    Player* player = GET_PLAYER(camera->play);
    s32 i;

    CopyVec3f(&sp64, arg2);
    playerFocus = FUN_0016ea1c(&player->actor); // playerFocus unused
    sp90 = *arg3;

    angleCount = ARRAY_COUNT(D_801B9E18);

    for (i = 0; i < angleCount; i++) {
        OLib_AddVecGeoToVec3f(&sp30, arg2, &sp90);
        CopyVec3f(arg1, &sp30);

        if (!Camera_CheckOOB(camera, arg1, &sp64) && !func_800CBC30(camera, arg2->y, arg1->y) &&
            !CollisionCheck_LineOCCheck(camera->play, &camera->play->colChkCtx, arg2, arg1, exclusions,
                                        numExclusions)) {
            break;
        }

        sp90.yaw = D_801B9E18[i] + arg3->yaw;
        rand = Rand_ZeroOne();
        sp90.pitch = D_801B9E34[i] + TRUNCF_BINANG(arg3->pitch * rand);

        if (sp90.pitch > 0x36B0) {
            sp90.pitch -= 0x3E80;
        }
        if (sp90.pitch < -0x36B0) {
            sp90.pitch += 0x3A98;
        }

        sp90.r *= 0.9f;
        CopyVec3f(&sp64, arg2);
    }

    *arg3 = sp90;

    if (i == angleCount) {
        ret = -1;
    } else {
        ret = i;
    }

    return ret;
}
#endif
}
