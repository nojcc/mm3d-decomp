// The zora. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Zow/z_en_zow.h, as far
// as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOW_H
#define MM3D_Z_EN_ZOW_H

#include "global.h"
#include "game/actors/En_Zo/z_en_zo.h" // ZORA_LIMB_MAX

#ifdef __cplusplus
extern "C" {
#endif

extern ColliderCylinderInit sEnZowCylinderInit; // 0x00687B54, mm's sCylinderInit

struct EnZow;

typedef void (*EnZowActionFunc)(struct EnZow*, PlayState*);

typedef struct EnZowStruct {
    /* 0x00 */ u8 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ char unk_0C[0x3];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ Vec3f unk_14;
    /* 0x20 */ Vec3f unk_20;
    /* 0x2C */ Vec3f unk_2C;
} EnZowStruct; // size = 0x38

typedef struct EnZow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo; // MM3D's: the object's archive, for the skeleton
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ SkelJoint jointTable[ZORA_LIMB_MAX];
    /* 0x724 */ SkelJoint morphTable[ZORA_LIMB_MAX];
    /* 0xB68 */ FaceAnimations faceAnims; // MM3D's
    /* 0xD58 */ char unk_D58[0x4];
    /* 0xD5C */ s16 animIndex;
    /* 0xD5E */ u16 unk_2CA;
    /* 0xD60 */ s16 unk_2CC;
    /* 0xD62 */ s16 unk_2CE; // mm's unk_2CE
    /* 0xD64 */ EnZowStruct unk_2D0[15];
    /* 0x10AC */ EnZowActionFunc actionFunc;
} EnZow;

#define ENZOW_GET_F(thisx) ((thisx)->params & 0xF)
#define ENZOW_F_1 1

#define WEEKEVENTREG_78_02 PACK_WEEKEVENTREG_FLAG(78, 0x02)
#define WEEKEVENTREG_78_04 PACK_WEEKEVENTREG_FLAG(78, 0x04)
#define WEEKEVENTREG_78_08 PACK_WEEKEVENTREG_FLAG(78, 0x08)
#define WEEKEVENTREG_78_10 PACK_WEEKEVENTREG_FLAG(78, 0x10)

void func_80BDCDA8(EnZow* self, EnZowStruct* ptr); // 0x3467C4
void func_80BDD350(EnZow* self, PlayState* play);  // 0x577CF8
void func_80BDD79C(EnZow* self, PlayState* play);  // 0x589B7C
void func_80BDD6BC(EnZow* self, PlayState* play);  // 0x25A25C
// func_80BDD490 and func_80BDD570 are named from func_80BDD634 (0x2ACB70), which calls 0x3E4D94 first and then
// stores 0x3C0D3C as the action function once Actor_TalkOfferAccepted passes, as mm's does. 0x3E4D94 also has mm's
// body: velocity.y cleared, xzDistToPlayer tested against 440.0f, animation 2 once past it, else animation 0 when
// unk_2CA bit 2 is set. 0x3C0D3C calls 0x3E4D94 and then Message_GetState, as mm's func_80BDD570 does.
void func_80BDD490(EnZow* self, PlayState* play); // 0x3E4D94
void func_80BDD570(EnZow* self, PlayState* play); // 0x3C0D3C
void func_80BDD634(EnZow* self, PlayState* play); // 0x2ACB70

#ifdef __cplusplus
}
#endif

#endif
