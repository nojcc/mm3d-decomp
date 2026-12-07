// A Black or White Boe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mkk/z_en_mkk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MKK_H
#define MM3D_Z_EN_MKK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMkk;

typedef void (*EnMkkActionFunc)(struct EnMkk*, PlayState*);

// MM3D's offsets.
typedef struct EnMkk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x3B8];
    /* 0x5B0 */ EnMkkActionFunc actionFunc;
    /* 0x5B4 */ u8 primColorSelect;
    /* 0x5B5 */ u8 unk_149; // mm's names, after their offsets there
    /* 0x5B6 */ u8 alpha;
    /* 0x5B7 */ u8 unk_14B;
    /* 0x5B8 */ u8 unk_14C;
    /* 0x5BA */ s16 unk_14E;
    /* 0x5BC */ char unk_5BC[0x28];
    /* 0x5E4 */ f32 unk_178;
    /* 0x5E8 */ ColliderSphere collider;
} EnMkk;

void func_80A4E1F0(EnMkk* self, PlayState* play); // 0x56BAB0
void func_80A4E100(EnMkk* self, PlayState* play); // 0x26FC90
void EnMkk_Update(Actor* thisx, PlayState* play); // 0x39F9DC
void EnMkk_Draw(Actor* thisx, PlayState* play);   // 0x39F8B4

#ifdef __cplusplus
}
#endif

#endif
