// The Garo/Gibdo poster in the Music Box House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Mu_Pict/z_obj_mu_pict.h; its fields at MM3D's offsets, 0xB4 past mm's.
#ifndef MM3D_Z_OBJ_MU_PICT_H
#define MM3D_Z_OBJ_MU_PICT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjMuPict;

typedef void (*ObjMuPictActionFunc)(struct ObjMuPict*, PlayState*);

#define OBJMUPICT_GET_F000(thisx) (((thisx)->params & 0xF000) >> 0xC)

typedef struct ObjMuPict {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjMuPictActionFunc actionFunc;
    /* 0x1FC */ s16 unk148;
    /* 0x1FE */ s16 unk14A;
    /* 0x200 */ u16 textId;
} ObjMuPict;

void ObjMuPict_Init(Actor* thisx, PlayState* play);   // 0x438A04
void func_80C06B5C(ObjMuPict* self);                  // 0x4E5F9C
void func_80C06B70(ObjMuPict* self, PlayState* play); // 0x4886B4
void func_80C06C68(ObjMuPict* self, PlayState* play); // 0x488670
void func_80C06CD8(ObjMuPict* self, PlayState* play); // 0x40A2C4

#ifdef __cplusplus
}
#endif

#endif
