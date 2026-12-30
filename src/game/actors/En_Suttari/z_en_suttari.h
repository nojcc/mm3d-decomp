// The Sakon's Hideout thief in town. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Suttari/z_en_suttari.h, as far as it is used.
#ifndef MM3D_Z_EN_SUTTARI_H
#define MM3D_Z_EN_SUTTARI_H

#include "global.h"
#include "game/actors/En_Fsn/z_en_fsn.h"
#include "game/actors/En_Door/z_en_door.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSuttari;

typedef void (*EnSuttariActionFunc)(struct EnSuttari*, PlayState*);

typedef struct EnSuttari {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnFsn* enFsn;
    /* 0x1FC */ EnSuttariActionFunc actionFunc;
    /* 0x200 */ char unk_200[0x4];
    /* 0x204 */ SkelAnime skelAnime;
    /* 0x290 */ char unk_290[0x684];
    /* 0x914 */ ColliderCylinder collider;
    /* 0x96C */ u16 flags1;
    /* 0x96E */ u16 flags2;
    /* 0x970 */ u16 textId;
    /* 0x972 */ char unk_972[0x2];
    /* 0x974 */ Path* paths[2];
    /* 0x97C */ s32 unk1F4[2]; // mm's name
    /* 0x984 */ char unk_984[0x20];
    /* 0x9A4 */ Vec3s headRot;
    /* 0x9AA */ Vec3s torsoRot;
    /* 0x9B0 */ char unk_9B0[0x12];
    /* 0x9C2 */ s16 fidgetTableY[16]; // one per limb; EnSuttari_Update passes 16 (0x45F53C)
    /* 0x9E2 */ s16 fidgetTableZ[16];
    /* 0xA02 */ char unk_A02[0xB8];
    /* 0xABA */ s16 unk3F2; // mm's name, after its offset there
    /* 0xABC */ s16 unk3F4; // mm's name, after its offset there
    /* 0xABE */ s16 unk3F6; // mm's name, after its offset there
    /* 0xAC0 */ char unk_AC0[0xC];
    /* 0xACC */ Path* timePath;
    /* 0xAD0 */ Vec3f timePathTargetPos;
    /* 0xADC */ f32 timePathProgress;
    /* 0xAE0 */ s32 timePathTotalTime;
    /* 0xAE4 */ s32 timePathWaypointTime;
    /* 0xAE8 */ s32 timePathWaypoint;
    /* 0xAEC */ f32 timePathElapsedTime; // MM3D's is a float (mm's s32)
    /* 0xAF0 */ u8 scheduleResult;
    /* 0xAF1 */ char unk_AF1[0x1];
    /* 0xAF2 */ s16 timePathTimeSpeed;
    /* 0xAF4 */ s32 unk42C;   // mm's name, after its offset there
    /* 0xAF8 */ s32 unk430;   // mm's name, after its offset there
    /* 0xAFC */ s16 unk434;   // mm's name, after its offset there
    /* 0xAFE */ s16 unk436;   // mm's name, after its offset there
    /* 0xB00 */ Vec3f unk438; // mm's name, after its offset there
    /* 0xB0C */ Vec3f unk444; // mm's name, after its offset there
    /* 0xB18 */ s32 animIndex;
    /* 0xB1C */ char unk_B1C[0x2];
    /* 0xB1E */ s16 csIdList[2];
    /* 0xB22 */ s16 csIdIndex;
    /* 0xB24 */ Vec3f unk_B24; // MM3D's: where func_80BACD2C puts the Bomb Shop thief back off a ledge
    /* 0xB30 */ u8 unk_B30;    // MM3D's: set where mm moves the actor with gravity
} EnSuttari;

#define SUTTARI_ANIM_0 0
#define SUTTARI_ANIM_1 1
#define SUTTARI_ANIM_2 2
#define SUTTARI_ANIM_7 7
#define SUTTARI_ANIM_8 8

extern AnimationInfo sEnSuttariAnimationInfo[];   // 0x00683FD0, mm's sAnimationInfo
extern ScheduleScript sEnSuttariScheduleScript[]; // 0x0068412A, mm's D_80BAE820
extern s32 D_00684208[]; // 0x00684208, mm's D_80BAE8F8: additional path limit by schedule result

void func_80BADA9C(EnSuttari* self, PlayState* play); // 0x389094
#define ENSUTTARI_GET_PATH_INDEX(thisx) (((thisx)->params & 0x7E00) >> 9)
#define ENSUTTARI_PATH_INDEX_NONE 0x3F

void EnSuttari_Init(Actor* thisx, PlayState* play);   // 0x402B64
void func_80BAC6E8(EnSuttari* self, PlayState* play); // 0x2B18C4
void func_80BAAB78(EnSuttari* self, PlayState* play); // 0x4198F8
void func_80BADD0C(EnSuttari* self, PlayState* play); // 0x3EE34C
void func_80BACA14(EnSuttari* self, PlayState* play); // 0x2B1718
void func_80BACBB0(EnSuttari* self, PlayState* play); // 0x317478
void func_80BACE4C(EnSuttari* self, PlayState* play); // 0x2B16B8
void func_80BAD004(EnSuttari* self, PlayState* play); // 0x347190
void func_80BAD5F8(EnSuttari* self, PlayState* play); // 0x3C25E0
void func_80BAD7F8(EnSuttari* self, PlayState* play); // 0x3EDF30
void func_80BADF3C(EnSuttari* self, PlayState* play); // 0x317214
void func_80BAD130(EnSuttari* self, PlayState* play); // 0x388FCC
void func_80BAD230(EnSuttari* self, PlayState* play); // 0x3EE184
void func_80BAD380(EnSuttari* self, PlayState* play); // 0x2D3D98
void func_80BADE14(EnSuttari* self, PlayState* play); // 0x2D3D2C
void func_80BAC2FC(EnSuttari* self, PlayState* play); // 0x471FB0

void func_80BABA90(EnSuttari* self, s32 arg1, u8 arg2);                              // 0x547B78
s32 func_80BABF64(EnSuttari* self, PlayState* play, ScheduleOutput* scheduleOutput); // 0x419CE4

s32 EnSuttari_OverrideLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x535DE0

s32 FUN_00529ef4(Actor* thisx, PlayState* play); // 0x529EF4, mm's func_80BAC220

static inline s16 EnSuttari_GetDistSqAndOrient(Path* path, s32 index, Vec3f* pos, f32* distSq) {
    Vec3s* points;
    f32 diffX;
    f32 diffZ;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[index];
        diffX = points->x - pos->x;
        diffZ = points->z - pos->z;
    } else {
        diffX = 0.0f;
        diffZ = 0.0f;
    }

    *distSq = SQ(diffX) + SQ(diffZ);
    return RAD_TO_BINANG(Math_Atan2F_XY(diffZ, diffX));
}

#ifdef __cplusplus
}
#endif

#endif
