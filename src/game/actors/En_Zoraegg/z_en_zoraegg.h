// The Zora eggs and the hatchlings. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zoraegg/z_en_zoraegg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZORAEGG_H
#define MM3D_Z_EN_ZORAEGG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZoraegg;

typedef void (*EnZoraeggActionFunc)(struct EnZoraegg*, PlayState*);

typedef struct EnZoraegg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x474];
    /* 0x6FC */ s16 unk_6FC; // mm's unk_1E8
    /* 0x6FE */ char unk_6FE[0x2];
    /* 0x700 */ u8 unk_700; // mm's unk_1EC
    /* 0x701 */ char unk_701[0x1];
    /* 0x702 */ u8 unk_702; // mm's unk_1EE
    /* 0x703 */ char unk_703[0x1];
    /* 0x704 */ u16 cueType;
    /* 0x706 */ char unk_706[0x6];
    /* 0x70C */ EnZoraeggActionFunc actionFunc;
} EnZoraegg; // size = 0x710, the profile's

// mm's z64save.h.
#define EVENTINF_33 0x33

void func_80B32A88(EnZoraegg* self, PlayState* play); // 0x2CF530
void FUN_0030ec4c(EnZoraegg* self, PlayState* play);  // 0x30EC4C: mm's func_80B32B70, not written yet
void func_80B32BB8(EnZoraegg* self, PlayState* play); // 0x38240C
void FUN_0057ac2c(EnZoraegg* self, PlayState* play);  // 0x57AC2C: mm's func_80B32928, not written yet
void FUN_002cf5b0(EnZoraegg* self, PlayState* play);  // 0x2CF5B0: mm's func_80B32B10
void FUN_0038250c(EnZoraegg* self, PlayState* play);  // 0x38250C: mm's func_80B32B3C
void FUN_0030ee70(EnZoraegg* self, PlayState* play);  // 0x30EE70: mm's func_80B32644
void FUN_00341d24(EnZoraegg* self, PlayState* play);  // 0x341D24: mm's func_80B326F4
void func_80B32820(EnZoraegg* self, PlayState* play); // 0x3EA9DC
void FUN_00464170(Actor* thisx, PlayState* play);     // 0x464170: mm's EnZoraegg_Draw, not written yet

#ifdef __cplusplus
}
#endif

#endif
