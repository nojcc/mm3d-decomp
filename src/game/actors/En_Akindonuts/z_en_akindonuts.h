// The Business Scrubs who trade deeds and sell items. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AKINDONUTS_H
#define MM3D_Z_EN_AKINDONUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENAKINDONUTS_GET_3(thisx) ((thisx)->params & 3)

#define ENAKINDONUTS_3_2 2
#define ENAKINDONUTS_ANIM_0 0
#define ENAKINDONUTS_ANIM_2 2
#define ENAKINDONUTS_ANIM_3 3
#define ENAKINDONUTS_ANIM_4 4
#define ENAKINDONUTS_ANIM_5 5
#define ENAKINDONUTS_ANIM_6 6
#define ENAKINDONUTS_ANIM_10 10
#define ENAKINDONUTS_ANIM_16 16
#define ENAKINDONUTS_ANIM_17 17
#define ENAKINDONUTS_ANIM_18 18

struct EnAkindonuts;

typedef void (*EnAkindonutsActionFunc)(struct EnAkindonuts*, PlayState*);
typedef void (*EnAkindonutsUnkFunc)(struct EnAkindonuts*, PlayState*);

typedef struct EnAkindonuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xAF8];
    /* 0xD7C */ EnAkindonutsActionFunc actionFunc;
    /* 0xD80 */ EnAkindonutsUnkFunc unk_2DC; // mm's name, a function pointer
    /* 0xD84 */ ColliderCylinder collider;
    /* 0xDDC */ u16 unk_32C; // mm's name, after its offset there; likewise below
    /* 0xDDE */ char unk_DDE[0x2];
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ char unk_DE4[0x4];
    /* 0xDE8 */ s16 animIndex;
    /* 0xDEA */ s16 unk_33A;
    /* 0xDEC */ u16 unk_33C;
    /* 0xDEE */ char unk_DEE[0xE];
    /* 0xDFC */ f32 unk_34C;
    /* 0xE00 */ char unk_E00[0x2];
    /* 0xE02 */ s16 unk_352;
    /* 0xE04 */ char unk_E04[0x2];
    /* 0xE06 */ s16 unk_356;
    /* 0xE08 */ f32 unk_358;
    /* 0xE0C */ s16 unk_35C;
    /* 0xE0E */ char unk_E0E[0x4];
    /* 0xE12 */ s16 unk_362;
    /* 0xE14 */ s16 unk_364;
    /* 0xE16 */ s8 unk_366;
    /* 0xE17 */ char unk_E17[0x1];
    /* 0xE18 */ s16 unk_368;
} EnAkindonuts;

void func_80BEFAF0(EnAkindonuts* self, PlayState* play);
void func_80BEEDC0(EnAkindonuts* self, PlayState* play); // 0x3F43DC
void func_80BEF83C(EnAkindonuts* self, PlayState* play); // 0x3C9B88
void func_80BEF360(EnAkindonuts* self, PlayState* play); // 0x4776E0
void func_80BEEFA8(EnAkindonuts* self, PlayState* play); // 0x477930
void func_80BEEE10(EnAkindonuts* self, PlayState* play); // 0x49B118
void func_80BEEB20(EnAkindonuts* self, PlayState* play); // 0x3C9D3C
void func_80BEF20C(EnAkindonuts* self, PlayState* play); // 0x4520A8
void func_80BEF18C(EnAkindonuts* self, PlayState* play); // 0x4778D0
void func_80BEF450(EnAkindonuts* self, PlayState* play); // 0x49B0C0
void func_80BEF4B8(EnAkindonuts* self, PlayState* play); // 0x4B6330
void FUN_004776b8(Actor* thisx, PlayState* play);        // 0x4776B8, mm's EnAkindonuts_Destroy

#ifdef __cplusplus
}
#endif

#endif
