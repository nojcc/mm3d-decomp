// Beaver Bros., the younger brother. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Az/z_en_az.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AZ_H
#define MM3D_Z_EN_AZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAz;

typedef void (*EnAzActionFunc)(struct EnAz*, PlayState*);

typedef struct EnAz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAzActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x8E4];
    /* 0xB70 */ s32 animIndex;        // mm's
    /* 0xB74 */ ActorPathing unk_300; // mm's unk_300
    /* 0xBE0 */ f32 unk_36C;          // mm's unk_36C
    /* 0xBE4 */ char unk_BE4[0x4];
    /* 0xBE8 */ u16 unk_374; // mm's name
    /* 0xBEA */ char unk_BEA[0x28];
    /* 0xC12 */ s16 unk_39E; // mm's unk_39E
    /* 0xC14 */ char unk_C14[0x4];
    /* 0xC18 */ f32 unk_3A4; // mm's unk_3A4
    /* 0xC1C */ char unk_C1C[0x1A];
    /* 0xC36 */ s16 unk_3C2; // mm's unk_3C2
    /* 0xC38 */ s16 unk_3C4; // mm's unk_3C4
    /* 0xC3A */ char unk_C3A[0xA];
    /* 0xC44 */ s16 csId; // mm's csIdList[0]
} EnAz;

void func_80A982E0(PlayState* play, ActorPathing* actorPath); // 0x289E78
s32 func_80A95B34(PlayState* play, ActorPathing* actorPath);  // 0x4B0140
// mm's SubS_ActorPathing_MoveWithGravity.
s32 FUN_005451d4(PlayState* play, ActorPathing* actorPath); // 0x5451D4
void func_80A95FE8(EnAz* self, PlayState* play);            // 0x3BD4B0

extern AnimationSpeedInfo D_0067031C[];          // 0x0067031C, mm's sAnimationSpeedInfo
void FUN_002a7490(EnAz* self, PlayState* play);  // 0x2A7490
void EnAz_Draw(Actor* thisx, PlayState* play);   // 0x3528FC
void func_80A97C4C(EnAz* self, PlayState* play); // 0x5676D0
void func_80A95CEC(EnAz* self, PlayState* play); // 0x557F18
void func_80A95E88(EnAz* self, PlayState* play); // 0x30C6FC
void FUN_002564c4(EnAz* self, PlayState* play);  // 0x2564C4: mm's func_80A97AB4
void FUN_0021296c(EnAz* self, PlayState* play);  // 0x21296C: mm's func_80A979F4

#ifdef __cplusplus
}
#endif

#endif
