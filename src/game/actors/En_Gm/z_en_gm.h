// The Gorman brothers' innkeeper-side Gorman (mm's EnGm). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gm/z_en_gm.h, as far as EnGm_ChangeAnim reads it.
#ifndef MM3D_Z_EN_GM_H
#define MM3D_Z_EN_GM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGm;

typedef s32 (*EnGmMsgScriptCallback)(struct EnGm*, PlayState*); // mm's MsgScriptCallback

// Its unk_ names are mm's, after their offsets there, 0xB0C bytes earlier.
typedef struct EnGm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x29C];
    /* 0x524 */ f32 unk_524;
    /* 0x528 */ char unk_528[0x18];
    /* 0x540 */ Path* timePath;
    /* 0x544 */ char unk_544[0x2A];
    /* 0x56E */ s8 objectSlot;
    /* 0x56F */ char unk_56F[0x941];
    /* 0xEB0 */ u16 unk_3A4;
    /* 0xEB2 */ char unk_EB2[0x2];
    /* 0xEB4 */ f32 animPlaySpeed;
    /* 0xEB8 */ char unk_EB8[0x1C];
    /* 0xED4 */ s16 unk_3C8;
    /* 0xED6 */ s16 unk_3CA;
    /* 0xED8 */ s16 unk_3CC;
    /* 0xEDA */ s16 unk_3CE;
    /* 0xEDC */ char unk_EDC[0x10];
    /* 0xEEC */ s16 unk_3E0;
    /* 0xEEE */ char unk_EEE[0x2];
    /* 0xEF0 */ EnGmMsgScriptCallback msgScriptCallback;
    /* 0xEF4 */ s32 animIndex;
    /* 0xEF8 */ char unk_EF8[0x30];
    /* 0xF28 */ void* unk_F28;
    /* 0xF2C */ char unk_F2C[0x2];
    /* 0xF2E */ u8 unk_F2E;
} EnGm; // size = 0xF30

extern AnimationInfoS sEnGmAnimationInfo[]; // 0x00677B68, mm's sAnimationInfo

s32 EnGm_ChangeAnim(EnGm* self, PlayState* play, s32 animIndex); // 0x299B24
s32 FUN_0041294c(EnGm* self, PlayState* play);                   // 0x41294C
s32 FUN_004ad154(EnGm* self, PlayState* play);                   // 0x4AD154

extern s32 D_006777E8[]; // 0x006777E8, a path's limit for each schedule result
s32 func_8094F7D0(EnGm* self, PlayState* play, ScheduleOutput* scheduleOutput, u8 actorCategory,
                  s16 actorId); // 0x2603E8

#ifdef __cplusplus
}
#endif

#endif
