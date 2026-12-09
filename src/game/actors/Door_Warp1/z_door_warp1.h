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

// mm's fields, at MM3D's offsets; MM3D adds a second skeleton (0x20C) and model slots, and drops unk_1C6/unk_1C8.
typedef struct DoorWarp1 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ SkelAnime skelAnime2; // the crystal (func_808B9FD0 plays its animation 4)
    /* 0x294 */ char unk_294[0x14];
    /* 0x2A8 */ SkelAnime skelAnime;
    /* 0x330 */ char unk_330[0x1];
    /* 0x331 */ u8 unk_331;
    /* 0x332 */ char unk_332[0x2];
    /* 0x334 */ struct DmHina* unk_1A0; // mm's name, after its offset there; likewise below
    /* 0x338 */ f32 unk_1A4;
    /* 0x33C */ f32 unk_1A8;
    /* 0x340 */ f32 unk_1AC;
    /* 0x344 */ f32 unk_1B0;
    /* 0x348 */ f32 unk_1B4;
    /* 0x34C */ f32 unk_1B8;
    /* 0x350 */ f32 unk_1BC;
    /* 0x354 */ f32 unk_1C0;
    /* 0x358 */ f32 unk_1C4; // a float in MM3D (mm's s16)
    /* 0x35C */ s16 unk_1CA;
    /* 0x35E */ s16 unk_1CC;
    /* 0x360 */ s16 unk_1CE;
    /* 0x362 */ u16 unk_1D0;
    /* 0x364 */ s8 unk_1D2;
    /* 0x365 */ u8 unk_1D3;
    /* 0x366 */ u8 unk_1D4;
    /* 0x367 */ char unk_367[0x1];
    /* 0x368 */ DoorWarp1ActionFunc actionFunc;
    /* 0x36C */ LightNode* unk_1DC;
    /* 0x370 */ LightInfo unk_1E0;
    /* 0x388 */ LightNode* unk_1F0;
    /* 0x38C */ LightInfo unk_1F4;
    /* 0x3A4 */ u8 unk_202;
    /* 0x3A5 */ u8 unk_203;
    /* 0x3A6 */ char unk_3A6[0x2];
    /* 0x3A8 */ f32 unk_204;
    /* 0x3AC */ u8 cueId;
    /* 0x3AD */ char unk_3AD[0x5];
    /* 0x3B2 */ u8 unk_3B2; // MM3D's: set when the cue to open the warp arrives
    /* 0x3B3 */ char unk_3B3[0x5];
} DoorWarp1; // size = 0x3B8

#define DOORWARP1_GET_FF(thisx) ((thisx)->params & 0xFF)
#define DOORWARP1_GET_FF00_1(thisx) (((thisx)->params >> 8) & 0xFF)
#define DOORWARP1_GET_FF00_3(thisx) ((thisx)->params >> 8)

// Animations are indices in MM3D: skelAnime2's crystal animation (mm's gWarpCrystalAnim), and two of skelAnime's.
#define gWarpCrystalAnim ((struct AnimationHeader*)4)
#define DOORWARP1_ANIM_2 ((struct AnimationHeader*)2)
#define DOORWARP1_ANIM_3 ((struct AnimationHeader*)3)

#define ENDOORWARP1_FF_2 2
#define ENDOORWARP1_FF_6 6

typedef enum DoorWarp1Remains {
    /* 0 */ DOORWARP1_REMAINS_NONE,
    /* 1 */ DOORWARP1_REMAINS_ODOLWA,
    /* 2 */ DOORWARP1_REMAINS_GOHT,
    /* 3 */ DOORWARP1_REMAINS_GYORG,
    /* 4 */ DOORWARP1_REMAINS_TWINMOLD
} DoorWarp1Remains;

extern s16 D_808BC000; // 0x0066AA90: the frames func_808B98A8 waits before the exit
extern f32 D_808BC004; // 0x0066AA9C

void func_808B9094(DoorWarp1* self, PlayState* play);           // 0x4C4848
void func_808B90CC(DoorWarp1* self, PlayState* play);           // 0x4C48C8
void func_808B921C(DoorWarp1* self, PlayState* play);           // 0x4C4A90
void func_808B93A0(DoorWarp1* self, PlayState* play);           // 0x4D2D40
void func_808B94A4(DoorWarp1* self, PlayState* play);           // 0x4D2E1C
void func_808B9524(DoorWarp1* self, PlayState* play);           // 0x4D2ED4
void func_808B958C(DoorWarp1* self, PlayState* play);           // 0x4C4BF0
void func_808B96B0(DoorWarp1* self, PlayState* play);           // 0x256C50
void func_808B977C(DoorWarp1* self, PlayState* play);           // 0x58BEA4
void func_808B9840(DoorWarp1* self, PlayState* play);           // 0x313F04
void func_808B98A8(DoorWarp1* self, PlayState* play);           // 0x5906F0
void func_808B9B30(DoorWarp1* self, PlayState* play);           // 0x4AC024
void func_808B9BE8(DoorWarp1* self, PlayState* play);           // 0x3DE218
void func_808B9CE8(DoorWarp1* self, PlayState* play);           // 0x29CDA8
void func_808B9E94(DoorWarp1* self, PlayState* play);           // 0x40E038
void func_808B9ED8(DoorWarp1* self, PlayState* play);           // 0x3B6A70
void func_808B9F10(DoorWarp1* self, PlayState* play);           // 0x3B70E4
void func_808B9FD0(DoorWarp1* self, PlayState* play);           // 0x3B6FAC
void func_808BA10C(DoorWarp1* self, PlayState* play);           // 0x345C50
void func_808BA550(DoorWarp1* self, PlayState* play);           // 0x3B71D4
void func_808BB8D4(DoorWarp1* self, PlayState* play, s32 arg2); // 0x2A2C58
s32 DoorWarp1_GetRemains(DoorWarp1* self, PlayState* play);     // 0x389E44

#ifdef __cplusplus
}
#endif

#endif
