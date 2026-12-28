// A Bombchu. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Bom_Chu/z_en_bom_chu.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOM_CHU_H
#define MM3D_Z_EN_BOM_CHU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBomChu;

typedef void (*EnBomChuActionFunc)(struct EnBomChu*, PlayState*);

typedef struct EnBomChu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnBomChuActionFunc actionFunc;
    /* 0x1FC */ u8 shouldTimerCountDown;
    /* 0x1FD */ u8 isMoving;
    /* 0x1FE */ s16 timer;
    /* 0x200 */ Vec3f axisForwards;
    /* 0x20C */ Vec3f axisUp;
    /* 0x218 */ Vec3f axisLeft;
    /* 0x224 */ char unk_224[0x10];
    /* 0x234 */ s32 blure1Index;
    /* 0x238 */ s32 blure2Index;
    /* 0x23C */ ColliderSphere collider;
    /* 0x2A4 */ u8 unk_2A4; // MM3D's: set when the floor faces down (EnBomChu_UpdateFloorPoly)
    /* 0x2A5 */ char unk_2A5[0x3];
    /* 0x2A8 */ void* model; // MM3D's: freed by FUN_004d196c
} EnBomChu;

void EnBomChu_Destroy(Actor* thisx, PlayState* play);                                           // 0x3F6C18
void EnBomChu_Explode(EnBomChu* self, PlayState* play);                                         // 0x3BBFE8
s32 EnBomChu_UpdateFloorPoly(EnBomChu* self, struct CollisionPoly* floorPoly, PlayState* play); // 0x46F874
void FUN_002a57ac(EnBomChu* self, PlayState* play); // 0x2A57AC, mm's EnBomChu_WaitForDeath

#ifdef __cplusplus
}
#endif

#endif
