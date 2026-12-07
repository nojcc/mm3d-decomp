// Pierre the Scarecrow. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.h, as far as it is used.
#ifndef MM3D_Z_EN_KAKASI_H
#define MM3D_Z_EN_KAKASI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SUB_CAM_ID_DONE 0

typedef struct EnKakasi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x130];
    /* 0x328 */ s16 subCamId;
    /* 0x32C */ f32 subCamFov;
    /* 0x330 */ f32 subCamFovNext;
    /* 0x334 */ Vec3f subCamEye;
    /* 0x340 */ Vec3f subCamAt;
    /* 0x34C */ Vec3f unk22C; // mm's name, after its offset there
    /* 0x358 */ Vec3f subCamEyeNext;
    /* 0x364 */ Vec3f subCamAtNext;
} EnKakasi;

void func_8096FAAC(EnKakasi* self, PlayState* play); // 0x26B888

#ifdef __cplusplus
}
#endif

#endif
