// The Marine Research Lab's scientist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mk/z_en_mk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MK_H
#define MM3D_Z_EN_MK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MARINE_RESEARCHER_LIMB_HEAD 4 // MM3D's number

struct EnMk;

typedef void (*EnMkActionFunc)(struct EnMk*, PlayState*);

// MM3D's offsets.
typedef struct EnMk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x5B0];
    /* 0x88C */ Vec3s headRot;
    /* 0x892 */ s16 csIdList[2];
    /* 0x896 */ u16 unk_27A;
    /* 0x898 */ char unk_898[0x4];
    /* 0x89C */ EnMkActionFunc actionFunc;
} EnMk;

void func_8095954C(EnMk* self, PlayState* play); // 0x2A1B00
void func_809596A0(EnMk* self, PlayState* play); // 0x25E650
void func_80959774(EnMk* self, PlayState* play); // 0x25F36C
void func_80959A24(EnMk* self, PlayState* play); // 0x58485C
void func_80959C94(EnMk* self, PlayState* play); // 0x38581C
void func_80959D28(EnMk* self, PlayState* play); // 0x2AC1B8
void func_80959E18(EnMk* self, PlayState* play); // 0x5872C0
void EnMk_Update(Actor* thisx, PlayState* play); // 0x362A88

#ifdef __cplusplus
}
#endif

#endif
