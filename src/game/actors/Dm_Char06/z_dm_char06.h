// A cutscene model that fades out (mm's DmChar06). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char06/z_dm_char06.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR06_H
#define MM3D_Z_DM_CHAR06_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar06;

typedef void (*DmChar06ActionFunc)(struct DmChar06*, PlayState*);

typedef struct DmChar06 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
    /* 0x1FC */ DmChar06ActionFunc actionFunc;
    /* 0x200 */ char unk_200[0xC];
    /* 0x20C */ u8 alpha;
} DmChar06;

void DmChar06_HandleCutscene(DmChar06* self, PlayState* play); // 0x58B820
void FUN_003c7188(Actor* thisx, PlayState* play);              // 0x3C7188, mm's DmChar06_Destroy

#ifdef __cplusplus
}
#endif

#endif
