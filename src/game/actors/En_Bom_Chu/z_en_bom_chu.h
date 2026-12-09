// A Bombchu. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Bom_Chu/z_en_bom_chu.h,
// as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOM_CHU_H
#define MM3D_Z_EN_BOM_CHU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnBomChu {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ Vec3f axisForwards;
    /* 0x20C */ Vec3f axisUp;
    /* 0x218 */ Vec3f axisLeft;
    /* 0x224 */ char unk_224[0x80];
    /* 0x2A4 */ u8 unk_2A4; // MM3D's: set when the floor faces down (EnBomChu_UpdateFloorPoly)
} EnBomChu;

void EnBomChu_Explode(EnBomChu* self, PlayState* play);                                         // 0x3BBFE8
s32 EnBomChu_UpdateFloorPoly(EnBomChu* self, struct CollisionPoly* floorPoly, PlayState* play); // 0x46F874

#ifdef __cplusplus
}
#endif

#endif
