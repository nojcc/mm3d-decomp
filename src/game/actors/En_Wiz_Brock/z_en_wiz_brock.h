// A platform that a Wizrobe warps between. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wiz_Brock/z_en_wiz_brock.h.
#ifndef MM3D_Z_EN_WIZ_BROCK_H
#define MM3D_Z_EN_WIZ_BROCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWizBrock;

typedef void (*EnWizBrockActionFunc)(struct EnWizBrock*, PlayState*);

typedef struct EnWizBrock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnWizBrockActionFunc actionFunc;
    /* 0x210 */ s16 timer;
    /* 0x212 */ s16 unk_212; // mm's unk_1A6
    /* 0x214 */ s16 platformIndex;
    /* 0x216 */ s16 platformType;
    /* 0x218 */ f32 alpha;
    /* 0x21C */ void* model;       // MM3D's: FUN_001f4fec's
    /* 0x220 */ void* centerModel; // MM3D's: FUN_001f4fec's; FUN_005703dc sets its texture by platformType
} EnWizBrock;                      // size = 0x224

void EnWizBrock_Init(Actor* thisx, PlayState* play);                  // 0x46402C
void FUN_00464130(Actor* thisx, PlayState* play);                     // 0x464130, mm's EnWizBrock_Destroy
void EnWizBrock_SetupUpdateStatus(EnWizBrock* self, PlayState* play); // 0x30C358
void FUN_005703dc(EnWizBrock* self, PlayState* play);                 // 0x5703DC, mm's EnWizBrock_UpdateStatus

#ifdef __cplusplus
}
#endif

#endif
