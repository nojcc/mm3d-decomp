// A boss remains floating over its pedestal. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Hina/z_dm_hina.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_HINA_H
#define MM3D_Z_DM_HINA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum DmHinaRemains {
    /* 0 */ DMHINA_REMAINS_ODOLWA
} DmHinaRemains;

struct DmHina;

typedef void (*DmHinaActionFunc)(struct DmHina*, PlayState*);

typedef struct DmHina {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ DmHinaActionFunc actionFunc;
    /* 0x1FC */ f32 unk148; // mm's name, after its offset there; likewise below
    /* 0x200 */ f32 unk14C;
    /* 0x204 */ f32 unk150;
    /* 0x208 */ f32 unk154;
    /* 0x20C */ f32 unk158;
    /* 0x210 */ f32 unk15C;
    /* 0x214 */ Vec3f subCamEye;
    /* 0x220 */ Vec3f subCamAt;
    /* 0x22C */ char unk_22C[0x2];
    /* 0x22E */ s16 subCamId;
    /* 0x230 */ s16 unk17C;
    /* 0x232 */ u8 unk17E;
    /* 0x233 */ u8 unk17F;
    /* 0x234 */ u8 isDrawn;
    /* 0x235 */ char unk_235[0xB];
    /* 0x240 */ s32 frameCount; // MM3D's: counts the actor's frames; read where mm reads play->gameplayFrames
} DmHina;

void func_80A1F5AC(DmHina* self, PlayState* play); // 0x25B444
void func_80A1F470(DmHina* self, PlayState* play); // 0x57D91C
void func_80A1F63C(DmHina* self, PlayState* play); // 0x25B4C0
void func_80A1F56C(DmHina* self, PlayState* play); // 0x25B40C
void DmHina_Update(Actor* thisx, PlayState* play); // 0x3C802C

#ifdef __cplusplus
}
#endif

#endif
