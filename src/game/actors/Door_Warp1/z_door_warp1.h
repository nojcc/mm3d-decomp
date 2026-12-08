// The blue warp. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Warp1/z_door_warp1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_WARP1_H
#define MM3D_Z_DOOR_WARP1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoorWarp1;

typedef void (*DoorWarp1ActionFunc)(struct DoorWarp1*, PlayState*);

typedef struct DoorWarp1 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x9C];
    /* 0x2A8 */ SkelAnime skelAnime;
    /* 0x330 */ char unk_330[0x4];
    /* 0x334 */ struct DmHina* unk_1A0; // mm's name, after its offset there; likewise below
    /* 0x338 */ f32 unk_1A4;
    /* 0x33C */ f32 unk_1A8;
    /* 0x340 */ char unk_340[0x4];
    /* 0x344 */ f32 unk_1B0;
    /* 0x348 */ char unk_348[0x10];
    /* 0x358 */ f32 unk_1C4; // a float in MM3D (mm's s16)
    /* 0x35C */ s16 unk_1CA;
    /* 0x35E */ char unk_35E[0x4];
    /* 0x362 */ u16 unk_1D0;
    /* 0x364 */ char unk_364[0x4];
    /* 0x368 */ DoorWarp1ActionFunc actionFunc;
    /* 0x36C */ char unk_36C[0x4];
    /* 0x370 */ LightInfo unk_1E0;
    /* 0x388 */ char unk_388[0x1C];
    /* 0x3A4 */ u8 unk_202; // mm's name, after its offset there
    /* 0x3A5 */ u8 unk_203;
    /* 0x3A6 */ char unk_3A6[0x2];
    /* 0x3A8 */ f32 unk_204;
} DoorWarp1;

#define DOORWARP1_GET_FF(thisx) ((thisx)->params & 0xFF)
#define DOORWARP1_GET_FF00_1(thisx) (((thisx)->params >> 8) & 0xFF)
#define DOORWARP1_GET_FF00_3(thisx) ((thisx)->params >> 8)

#define ENDOORWARP1_FF_2 2
#define ENDOORWARP1_FF_6 6

typedef enum DoorWarp1Remains {
    /* 0 */ DOORWARP1_REMAINS_NONE,
    /* 1 */ DOORWARP1_REMAINS_ODOLWA
} DoorWarp1Remains;

extern s16 D_808BC000; // 0x0066AA90: the frames func_808B98A8 waits before the exit

void func_808B93A0(DoorWarp1* self, PlayState* play);           // 0x4D2D40
void func_808B9BE8(DoorWarp1* self, PlayState* play);           // 0x3DE218
void func_808BB8D4(DoorWarp1* self, PlayState* play, s32 arg2); // 0x2A2C58
s32 DoorWarp1_GetRemains(DoorWarp1* self, PlayState* play);     // 0x389E44

#ifdef __cplusplus
}
#endif

#endif
