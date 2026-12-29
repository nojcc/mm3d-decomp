// The Gorman jugglers (mm's EnJa). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ja/z_en_ja.h, as far as func_80BC22F4 reads it.
#ifndef MM3D_Z_EN_JA_H
#define MM3D_Z_EN_JA_H

#include "global.h"
#include "z3Dmsgevent.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJa;

typedef void (*EnJaActionFunc)(struct EnJa*, PlayState*);

#define ENJA_GET_3(thisx) (((thisx)->params & 3) & 0xFF)

typedef struct EnJa {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x918];
    /* 0xB10 */ EnJaActionFunc actionFunc;
    /* 0xB14 */ char unk_B14[0x58];
    /* 0xB6C */ u8 scheduleResult; // mm's name
    /* 0xB6D */ char unk_B6D[0x3];
    /* 0xB70 */ s32 msgScriptPos; // mm's name
    /* 0xB74 */ char unk_B74[0xA0];
    /* 0xC14 */ u16 unk_340; // mm's name
    /* 0xC16 */ char unk_C16[0x26];
    /* 0xC3C */ MsgScriptCallback msgScriptCallback; // mm's name
} EnJa;

void FUN_0029a244(EnJa* self, s32 animIndex);    // 0x29A244, mm's EnJa_ChangeAnim
void FUN_0036da58(EnJa* self, PlayState* play);  // 0x36DA58, mm's func_80BC21A8
void func_80BC22F4(EnJa* self, PlayState* play); // 0x51D0D4

extern MsgScript D_0067AA07[]; // 0x0067AA07
extern MsgScript D_0067AA26[]; // 0x0067AA26
extern MsgScript D_0067AA45[]; // 0x0067AA45
extern MsgScript D_0067AA64[]; // 0x0067AA64
extern MsgScript D_0067AA83[]; // 0x0067AA83
extern MsgScript D_0067AA99[]; // 0x0067AA99

#ifdef __cplusplus
}
#endif

#endif
