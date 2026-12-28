// The Goron Elder's son. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gk/z_en_gk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GK_H
#define MM3D_Z_EN_GK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGk;

// From mm's z_en_gk.c.
typedef enum {
    /*  -1 */ ENGK_ANIM_NONE = -1,
    /* 0x0 */ ENGK_ANIM_0,
    /* 0x1 */ ENGK_ANIM_1,
    /* 0x2 */ ENGK_ANIM_2,
    /* 0x3 */ ENGK_ANIM_3,
    /* 0x4 */ ENGK_ANIM_4,
    /* 0x5 */ ENGK_ANIM_5,
    /* 0x6 */ ENGK_ANIM_6,
    /* 0x7 */ ENGK_ANIM_7,
    /* 0x8 */ ENGK_ANIM_8,
    /* 0x9 */ ENGK_ANIM_9,
    /* 0xA */ ENGK_ANIM_10,
    /* 0xB */ ENGK_ANIM_11,
    /* 0xC */ ENGK_ANIM_12,
    /* 0xD */ ENGK_ANIM_MAX
} EnGkAnimation;

typedef void (*EnGkActionFunc)(struct EnGk*, PlayState*);

typedef struct EnGk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x1F4];
    /* 0x4D4 */ EnGkActionFunc actionFunc;
    /* 0x4D8 */ char unk_4D8[0xC];
    /* 0x4E4 */ u16 unk_4E4;
    /* 0x4E6 */ char unk_4E6[0x7C6];
    /* 0xCAC */ s16 animIndex;
    /* 0xCAE */ char unk_CAE[0x36];
    /* 0xCE4 */ u16 unk_31C;
} EnGk;

void func_80B52430(EnGk* self, PlayState* play); // 0x3FAD2C
void func_80B525E0(EnGk* self, PlayState* play); // 0x32226C
void FUN_00243c5c(EnGk* self, PlayState* play);  // 0x243C5C, mm's func_80B5216C
void FUN_005463b0(EnGk* self, PlayState* play);  // 0x5463B0, mm's func_80B5202C
void FUN_002dec84(EnGk* self, PlayState* play);
void FUN_00359648(EnGk* self, PlayState* play);
void FUN_0039a838(EnGk* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
