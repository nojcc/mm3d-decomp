// A seahorse. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ot/z_en_ot.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_OT_H
#define MM3D_Z_EN_OT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SEAHORSE_PARAMS(type, pathIndex, switchFlag) \
    (((pathIndex) & 0x7F) | (((switchFlag) & 0x7F) << 7) | (((type) & 3) << 0xE))
#define SEAHORSE_GET_TYPE(thisx) (((thisx)->params >> 14) & 3)

typedef enum SeahorseType {
    /* 0 */ SEAHORSE_TYPE_0,
    /* 1 */ SEAHORSE_TYPE_1,
    /* 2 */ SEAHORSE_TYPE_2
} SeahorseType;

struct EnOt;

typedef void (*EnOtActionFunc)(struct EnOt*, PlayState*);

typedef enum SeahorseAnimation {
    /* 0 */ SEAHORSE_ANIM_0,
    /* 1 */ SEAHORSE_ANIM_1,
    /* 2 */ SEAHORSE_ANIM_2
} SeahorseAnimation;

// The seahorse's limbs, as far as EnOt_PostLimbDraw reads them: mm's OBJECT_OT_LIMB_*, one lower in MM3D's skeleton.
#define OBJECT_OT_LIMB_01 0
#define OBJECT_OT_LIMB_04 3

// A bubble (func_80B5DF58), as mm has it.
typedef struct EnOtUnkStruct {
    /* 0x00 */ u8 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ char unk_44[0x8];
    /* 0x4C */ u8 unk_4C;
    /* 0x50 */ Vec3f unk_50;
} EnOtUnkStruct; // size = 0x5C

typedef struct EnOt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnOtActionFunc actionFunc;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x5A8];
    /* 0x830 */ s32 animIndex;
    /* 0x834 */ ActorPathing actorPath;
    /* 0x8A0 */ u16 unk_32C; // mm's name, after its offset there; likewise below
    /* 0x8A2 */ char unk_8A2[0x2];
    /* 0x8A4 */ Vec3f unk_330;
    /* 0x8B0 */ s32 type;
    /* 0x8B4 */ char unk_8B4[0x8];
    /* 0x8BC */ Vec3f unk_348;
    /* 0x8C8 */ char unk_8C8[0x2];
    /* 0x8CA */ s16 csIdList[4];
    /* 0x8D2 */ char unk_8D2[0x2];
    /* 0x8D4 */ struct EnOt* unk_360;
    /* 0x8D8 */ char unk_8D8[0x1C];
    /* 0x8F4 */ Vec3f unk_378;
    /* 0x900 */ u8 unk_384;
    /* 0x904 */ s32 unk_388;
    /* 0x908 */ s32 getItemId;
    /* 0x90C */ s16 unk_390;
    /* 0x90E */ char unk_90E[0x2];
    /* 0x910 */ Vec3f unk_394;
    /* 0x91C */ s16 unk_3A0;
    /* 0x920 */ EnOtUnkStruct unk_3A4[10];
    /* 0xCB8 */ s16 unk_73C;
    /* 0xCBA */ char unk_CBA[0x2];
    /* 0xCBC */ f32 unk_740;
    /* 0xCC0 */ Color_RGB8 unk_744;
    /* 0xCC3 */ char unk_CC3[0x5];
    /* 0xCC8 */ Vec3f unk_74C;
} EnOt;

extern AnimationSpeedInfo sEnOtAnimationSpeedInfo[]; // 0x00624E58, mm's sAnimationSpeedInfo

void func_80B5BE04(EnOt* self, PlayState* play);                                 // 0x37EA28
void func_80B5BED4(EnOt* self, PlayState* play);                                 // 0x37EABC
void func_80B5BFB8(EnOt* self, PlayState* play);                                 // 0x37EB2C
void func_80B5C1CC(EnOt* self, PlayState* play);                                 // 0x335A14
void func_80B5C25C(EnOt* self, PlayState* play);                                 // 0x55BD00
void func_80B5C3D8(EnOt* self, PlayState* play);                                 // 0x2C5378
void func_80B5C950(EnOt* self, PlayState* play);                                 // 0x380A8C
void func_80B5C6DC(EnOt* self, PlayState* play);                                 // 0x3098D8
void func_80B5C9C0(EnOt* self, PlayState* play);                                 // 0x56B72C
void func_80B5CA30(EnOt* self, PlayState* play);                                 // 0x2A80B4
void func_80B5CB0C(EnOt* self, PlayState* play);                                 // 0x27E400
void func_80B5CBEC(EnOt* self, PlayState* play);                                 // 0x490314
void func_80B5CCA0(EnOt* self, PlayState* play);                                 // 0x4D2670
void func_80B5CD40(EnOt* self, PlayState* play);                                 // 0x413BA0
void func_80B5CEC8(EnOt* self, PlayState* play);                                 // 0x30C814
void FUN_003e9dc4(EnOt* self, PlayState* play);                                  // 0x3E9DC4
void func_80B5D160(EnOt* self, PlayState* play);                                 // 0x2C87F4
void func_80B5D750(EnOt* self, PlayState* play);                                 // 0x55D3C4
void EnOt_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x48C28C
s32 EnOt_ActorPathing_Move(PlayState* play, ActorPathing* actorPath);            // 0x3C1AE0
s32 EnOt_ActorPathing_UpdateActorInfo(PlayState* play, ActorPathing* actorPath); // 0x3ECF64
void func_80B5CE6C(EnOt* self, PlayState* play);                                 // 0x4150A0

#ifdef __cplusplus
}
#endif

#endif
