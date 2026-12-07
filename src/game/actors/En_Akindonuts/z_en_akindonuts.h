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
#define ENAKINDONUTS_ANIM_2 2
#define ENAKINDONUTS_ANIM_3 3
#define ENAKINDONUTS_ANIM_4 4
#define ENAKINDONUTS_ANIM_10 10
#define ENAKINDONUTS_ANIM_16 16
#define ENAKINDONUTS_ANIM_17 17
#define ENAKINDONUTS_ANIM_18 18

struct EnAkindonuts;

typedef void (*EnAkindonutsActionFunc)(struct EnAkindonuts*, PlayState*);

typedef struct EnAkindonuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0xAFC];
    /* 0xD7C */ EnAkindonutsActionFunc actionFunc;
    /* 0xD80 */ char unk_D80[0x4];
    /* 0xD84 */ ColliderCylinder collider;
    /* 0xDDC */ u16 unk_32C; // mm's name, after its offset there; likewise below
    /* 0xDDE */ char unk_DDE[0xA];
    /* 0xDE8 */ s16 animIndex;
    /* 0xDEA */ s16 unk_33A;
    /* 0xDEC */ char unk_DEC[0x10];
    /* 0xDFC */ f32 unk_34C;
    /* 0xE00 */ char unk_E00[0x2];
    /* 0xE02 */ s16 unk_352;
    /* 0xE04 */ char unk_E04[0x2];
    /* 0xE06 */ s16 unk_356;
    /* 0xE08 */ char unk_E08[0xA];
    /* 0xE12 */ s16 unk_362;
} EnAkindonuts;

void func_80BEFAF0(EnAkindonuts* self, PlayState* play);
void func_80BEEDC0(EnAkindonuts* self, PlayState* play); // 0x3F43DC

#ifdef __cplusplus
}
#endif

#endif
