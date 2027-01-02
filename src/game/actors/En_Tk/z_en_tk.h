// Dampe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Tk/z_en_tk.h, as far as the
// functions in this directory read it.
#ifndef MM3D_Z_EN_TK_H
#define MM3D_Z_EN_TK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define NA_SE_EV_DIG_UP 0x100031E     // mm's 0x28C8 at the environment bank's offset
#define NA_SE_EN_GOLON_WALK 0x1000520 // mm's 0x38B8 at the enemy bank's offset

// mm's enum, of D_00686024 (mm's sAnimationSpeedInfo), which has a ninth entry in MM3D
typedef enum EnTkAnimation {
    /* -1 */ ENTK_ANIM_NONE = -1,
    /*  0 */ ENTK_ANIM_0,
    /*  1 */ ENTK_ANIM_1,
    /*  2 */ ENTK_ANIM_2,
    /*  3 */ ENTK_ANIM_3,
    /*  4 */ ENTK_ANIM_4,
    /*  5 */ ENTK_ANIM_5,
    /*  6 */ ENTK_ANIM_6,
    /*  7 */ ENTK_ANIM_7
} EnTkAnimation;

struct EnTk;

#define ENTK_GET_PATH_INDEX(thisx) (((thisx)->params >> 0xB) & 0x1F) // mm's

typedef void (*EnTkActionFunc)(struct EnTk*, PlayState*);

#define ENTK_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 4) & 0x7F) // mm's

typedef struct EnTk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnTkActionFunc actionFunc;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x9A8];
    /* 0xC88 */ Actor* unk_C88; // MM3D's own: the ACTOR_EN_BSB found in room 1
    /* 0xC8C */ u8 unk_2B0;
    /* 0xC8D */ char unk_C8D[0x3];
    /* 0xC90 */ Vec3f unk_2B4; // mm's names, after their offsets there
    /* 0xC9C */ s16 unk_2C0;
    /* 0xC9E */ s16 unk_2C2;
    /* 0xCA0 */ s16 unk_2C4;
    /* 0xCA2 */ char unk_CA2[0x4];
    /* 0xCA6 */ u16 unk_2CA;
    /* 0xCA8 */ char unk_CA8[0x4];
    /* 0xCAC */ s32 unk_2D0;
    /* 0xCB0 */ s32 animIndex;
    /* 0xCB4 */ char unk_CB4[0x8];
    /* 0xCBC */ s16 unk_2E4;
    /* 0xCBE */ u16 unk_2E6; // mm's name, after its offset there: the text to start
    /* 0xCC0 */ s16 csLength;
    /* 0xCC2 */ char unk_CC2[0x16];
    /* 0xCD8 */ Vec3f unk_300;
    /* 0xCE4 */ EnTkActionFunc unk_30C;
    /* 0xCE8 */ s16 unk_310;
    /* 0xCEA */ s16 csIdList[2];
    /* 0xCEE */ s16 unk_316;
    /* 0xCF0 */ char unk_CF0[0x2];
    /* 0xCF2 */ s16 unk_31A; // mm's names, after their offsets there
    /* 0xCF4 */ s16 unk_31C;
    /* 0xCF6 */ char unk_CF6[0x2];
    /* 0xCF8 */ f32 animCurFrame;
    /* 0xCFC */ Vec3f unk_324[6];
    /* 0xD44 */ s32 unk_36C;
    /* 0xD48 */ char unk_D48[0x64];
    /* 0xDAC */ Path* timePath;
    /* 0xDB0 */ char unk_DB0[0x2];
    /* 0xDB2 */ u16 unk_3CE;
    /* 0xDB4 */ char unk_DB4[0x14];
    /* 0xDC8 */ s32 timePathTotalTime;
    /* 0xDCC */ s32 timePathWaypointTime;
    /* 0xDD0 */ s32 timePathWaypoint;
    /* 0xDD4 */ f32 timePathElapsedTime; // MM3D's is a float (0x370D6C); mm's an s32
} EnTk;

void FUN_00370b24(EnTk* self, PlayState* play);  // 0x370B24, mm's func_80AECB6C
void FUN_002c8bb8(EnTk* self, PlayState* play);  // 0x2C8BB8, mm's func_80AED610
void FUN_00490f94(EnTk* self, PlayState* play);  // 0x490F94, mm's func_80AEDF5C
void FUN_004dffb4(EnTk* self, PlayState* play);  // 0x4DFFB4, mm's func_80AEE2C0
void func_80AEE9B0(EnTk* self, PlayState* play); // 0x44491C
void FUN_0048dd90(EnTk* self, PlayState* play);  // 0x48DD90, mm's func_80AEEAD4

void func_80AECA90(EnTk* self, PlayState* play);   // 0x27629C
void FUN_004eed10(EnTk* self, PlayState* play);    // 0x4EED10, mm's func_80AED898
void FUN_004af728(EnTk* self, PlayState* play);    // 0x4AF728, mm's func_80AED940
void FUN_004e7b60(EnTk* self, PlayState* play);    // 0x4E7B60, mm's func_80AEDE10
void func_80AEE4D0(EnTk* self, PlayState* play);   // 0x3BD6C4
void func_80AEE6B8(EnTk* self, PlayState* play);   // 0x3BBC10
void FUN_00564654(EnTk* self, PlayState* play);    // 0x564654, mm's func_80AEDC4C
void func_80AEF2D8(Actor* thisx, PlayState* play); // 0x4634C0
// 0x48C7A4, mm's EnTk_PostLimbDraw
void FUN_0048c7a4(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);

#ifdef __cplusplus
}
#endif

#endif
