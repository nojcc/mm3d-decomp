// The postman (mm's EnPm). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Pm/z_en_pm.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PM_H
#define MM3D_Z_EN_PM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENPM_GET_PATH_INDEX(thisx) ((thisx)->params & 0xFF)

// mm's, and MM3D's from 14 on.
typedef enum EnPmAnimation {
    /*  0 */ ENPM_ANIM_0,
    /*  2 */ ENPM_ANIM_2 = 2,
    /*  3 */ ENPM_ANIM_3,
    /*  4 */ ENPM_ANIM_4,
    /* 11 */ ENPM_ANIM_11 = 11,
    /* 13 */ ENPM_ANIM_13 = 13,
    /* 16 */ ENPM_ANIM_16 = 16,
    /* 18 */ ENPM_ANIM_18 = 18,
    /* 19 */ ENPM_ANIM_19
} EnPmAnimation;

typedef struct EnPm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8DC];
    /* 0xB60 */ Path* timePath;
    /* 0xB64 */ char unk_B64[0x5C];
    /* 0xBC0 */ u16 unk_356; // mm's name, after its offset there
    /* 0xBC2 */ char unk_BC2[0x12];
    /* 0xBD4 */ s16 unk_36C; // mm's name, after its offset there
    /* 0xBD6 */ char unk_BD6[0xA];
    /* 0xBE0 */ s16 unk_378; // mm's name, after its offset there
    /* 0xBE2 */ char unk_BE2[0x2];
    /* 0xBE4 */ MsgScriptCallback msgScriptCallback;
    /* 0xBE8 */ char unk_BE8[0x4];
    /* 0xBEC */ s32 animIndex;
} EnPm;

s32 FUN_0029a940(EnPm* self, s32 animIndex);             // 0x29A940, mm's EnPm_ChangeAnim
s32 func_80AF8478(struct Actor* thisx, PlayState* play); // 0x388F24
s32 FUN_003ba35c(struct Actor* thisx, PlayState* play);  // 0x3BA35C
s32 FUN_003e3148(struct Actor* thisx, PlayState* play);  // 0x3E3148
// 0x223534: the arguments and order of mm's AnimTaskQueue_AddActorMovement.
void FUN_00223534(PlayState* play, Actor* actor, SkelAnime* skelAnime, f32 moveDiffScale);

extern s32 D_00680AA8[]; // 0x00680AA8, a path's limit for each schedule result
s32 func_80AF95E8(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput); // 0x260748
s32 func_80AF8ED4(EnPm* self, PlayState* play, ScheduleOutput* scheduleOutput, u8 actorCategory,
                  s16 actorId); // 0x260510

#ifdef __cplusplus
}
#endif

#endif
