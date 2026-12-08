// Lady Blast's heart piece and the falling rocks and bombs of the Milk Road and Sakon cutscenes. From zeldaret/mm
// (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Col_Man/z_en_col_man.h, as far as it is used.
#ifndef MM3D_Z_EN_COL_MAN_H
#define MM3D_Z_EN_COL_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnColMan;

typedef void (*EnColManActionFunc)(struct EnColMan*, PlayState*);

#define EN_COL_MAN_HEART_PIECE 0
#define EN_COL_MAN_RECOVERY_HEART 1
#define EN_COL_MAN_CUTSCENE_BOMB 3

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Clear_Tag/z_en_clear_tag.h.
#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_SMALL_EXPLOSION 0

typedef struct EnColMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnColManActionFunc actionFunc;
    /* 0x1FC */ s16 type; // never used, only set
    /* 0x200 */ s32 hasSetRandomValues;
    /* 0x204 */ f32 scale;
    /* 0x208 */ ColliderCylinder collider;
} EnColMan;

void func_80AFE25C(EnColMan* self, PlayState* play);                          // 0x54CAE8
void EnColMan_SetHeartPieceCollectedAndKill(EnColMan* self, PlayState* play); // 0x2C43B4

#ifdef __cplusplus
}
#endif

#endif
