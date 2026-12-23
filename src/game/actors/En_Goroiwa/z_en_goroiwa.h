// The rolling boulder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GOROIWA_H
#define MM3D_Z_EN_GOROIWA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGoroiwa;

typedef void (*EnGoroiwaActionFunc)(struct EnGoroiwa*, PlayState*);

#define ENGOROIWA_GET_300(thisx) (((thisx)->params >> 8) & 3)

typedef enum EnGoroiwa300 {
    /* 0 */ ENGOROIWA_300_0,
    /* 1 */ ENGOROIWA_300_1,
    /* 3 */ ENGOROIWA_300_3 = 3
} EnGoroiwa300;

typedef struct EnGoroiwa {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[1];
    /* 0x268 */ EnGoroiwaActionFunc actionFunc;
    /* 0x26C */ char unk_26C[0x1C];
    /* 0x288 */ f32 unk_1C4; // mm's name
    /* 0x28C */ s16 unk_1C8; // mm's name
    /* 0x28E */ char unk_28E[0x2];
    /* 0x290 */ s16 unk_1CC;
    /* 0x292 */ char unk_292[0x2];
    /* 0x294 */ Vec3s* pathPoints;
    /* 0x298 */ s16 unk_1D4; // mm's name
    /* 0x29A */ s16 unk_1D6; // mm's name
    /* 0x29C */ s16 unk_1D8;
    /* 0x29E */ s16 unk_1DA; // mm's name
    /* 0x2A0 */ char unk_2A0[0x8];
    /* 0x2A8 */ s8 unk_1E4;
    /* 0x2A9 */ u8 unk_1E5;
    /* 0x2AA */ char unk_2AA[0x62];
    /* 0x30C */ s32 effectIndex; // MM3D's fields from here: FUN_003fb3a4 frees them
    /* 0x310 */ void* unk_310;
    /* 0x314 */ void* unk_314[2];
    /* 0x31C */ char unk_31C[0xC];
    /* 0x328 */ void* unk_328[2];
} EnGoroiwa;

#define NA_SE_PL_BODY_HIT 0x100003F

extern f32 D_80942DFC[]; // 0x0067839C

s32 func_8093F498(EnGoroiwa* self);                   // 0x4197C8
s32 func_8094156C(EnGoroiwa* self, PlayState* play);  // 0x2B81BC
void func_8093FC00(EnGoroiwa* self);                  // 0x2AF724
void func_809419D0(EnGoroiwa* self);                  // 0x2AE8FC
void func_80941A10(EnGoroiwa* self, PlayState* play); // 0x5295D0
void func_80941FA4(EnGoroiwa* self, PlayState* play); // 0x51812C

#ifdef __cplusplus
}
#endif

#endif
