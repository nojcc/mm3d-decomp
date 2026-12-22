// A large wooden crate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kibako2/z_obj_kibako2.h, as far as ObjKibako2_Update reads it.
#ifndef MM3D_Z_OBJ_KIBAKO2_H
#define MM3D_Z_OBJ_KIBAKO2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KIBAKO2_COLLECTIBLE_ID(thisx) ((thisx)->params & 0x3F)
#define KIBAKO2_COLLECTIBLE_FLAG(thisx) (((thisx)->params >> 0x8) & 0x7F)
#define KIBAKO2_SKULLTULA_SPAWN_PARAM(thisx) ((((thisx)->params & 0x1F) << 2) | 0xFF01)
#define KIBAKO2_CONTENTS(thisx) (((thisx)->params >> 0xF) & 1)

#define OBJKIBAKO2_CONTENTS_COLLECTIBLE 0
#define OBJKIBAKO2_CONTENTS_SKULLTULA 1

struct ObjKibako2;

typedef void (*ObjKibako2ActionFunc)(struct ObjKibako2*, PlayState*);

typedef struct ObjKibako2 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xC];
    /* 0x218 */ void* model;
    /* 0x21C */ char unk_21C[0x48];
    /* 0x264 */ ObjKibako2ActionFunc actionFunc;
    /* 0x268 */ u8 unk_1AC;
    /* 0x269 */ s8 skulltulaNoiseTimer;
    /* 0x26C */ void* unk_26C; // the model FUN_004884c0 draws
} ObjKibako2;

void ObjKibako2_Update(Actor* thisx, PlayState* play);   // 0x488500
void ObjKibako2_Draw(Actor* thisx, PlayState* play);     // 0x4B1B1C
void ObjKibako2_Kill(ObjKibako2* self, PlayState* play); // 0x526A20

#ifdef __cplusplus
}
#endif

#endif
