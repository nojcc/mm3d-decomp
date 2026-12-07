// The Bombers' leader, Jim, at the hideout entrance. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOM_BOWL_MAN_H
#define MM3D_Z_EN_BOM_BOWL_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBomBowlMan;

typedef void (*EnBomBowlManActionFunc)(struct EnBomBowlMan*, PlayState*);

typedef struct EnBomBowlMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x964];
    /* 0xB5C */ EnBomBowlManActionFunc actionFunc;
    /* 0xB60 */ char unk_B60[0xC];
    /* 0xB6C */ Path* path;
    /* 0xB70 */ s16 unk_298; // mm's name, after its offset there
    /* 0xB72 */ s16 pathIndex;
    /* 0xB74 */ s16 unk_29C; // likewise
    /* 0xB76 */ char unk_B76[0x2];
    /* 0xB78 */ Vec3f unk_2A0; // likewise
    /* 0xB84 */ char unk_B84[0x16];
    /* 0xB9A */ s16 unk_2C2; // likewise
    /* 0xB9C */ char unk_B9C[0x4];
    /* 0xBA0 */ f32 unk_2C8; // likewise
    /* 0xBA4 */ char unk_BA4[0xA];
    /* 0xBAE */ s16 csId;
} EnBomBowlMan;

#define ENBOMBOWLMAN_ANIM_RUN 18

void EnBomBowlMan_ChangeAnim(EnBomBowlMan* self, s32 animIndex, f32 playSpeed); // 0x2F7358
void EnBomBowlMan_Draw(Actor* thisx, PlayState* play);                          // 0x4D82E0
void func_809C5408(EnBomBowlMan* self, PlayState* play);                        // 0x3805D0
void func_809C5738(EnBomBowlMan* self, PlayState* play);                        // 0x33E380

#ifdef __cplusplus
}
#endif

#endif
