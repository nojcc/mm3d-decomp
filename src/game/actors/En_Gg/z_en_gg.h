// Darmani's ghost. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gg/z_en_gg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GG_H
#define MM3D_Z_EN_GG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGg;
struct EnGgStruct;

typedef void (*EnGgUnkFunc)(struct EnGgStruct*, PlayState*);

// MM3D's offsets, mm's names.
typedef struct EnGgStruct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ Vec3f unk_18;
    /* 0x24 */ Vec3f unk_24;
    /* 0x30 */ u8 animIndex;
    /* 0x34 */ EnGgUnkFunc unk_34;
    /* 0x38 */ EnGgUnkFunc unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48;
    /* 0x4C */ Actor* unk_4C;
    /* 0x50 */ char unk_50[0x4];
    /* 0x54 */ f32 unk_54;
} EnGgStruct; // size = 0x58

#define OBJECT_GG_LIMB_MAX 19

typedef void (*EnGgActionFunc)(struct EnGg*, PlayState*);

typedef struct EnGg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ SkelJoint jointTable[OBJECT_GG_LIMB_MAX];
    /* 0x6B8 */ SkelJoint morphTable[OBJECT_GG_LIMB_MAX];
    /* 0xA94 */ void* unk_A94;
    /* 0xA98 */ char faceAnims[0x1F0];
    /* 0xC88 */ EnGgActionFunc actionFunc;
    /* 0xC8C */ char unk_C8C[0x14];
    /* 0xCA0 */ s16 csId;
    /* 0xCA2 */ char unk_CA2[0x4];
    /* 0xCA6 */ s16 unk_2E2; // mm's name
    /* 0xCA8 */ s16 unk_2E4; // mm's name
    /* 0xCAA */ s16 animIndex;
    /* 0xCAC */ s16 unk_2E8; // mm's name, after its offset there
    /* 0xCAE */ char unk_CAE[0x1A];
    /* 0xCC8 */ s16 unk_304; // mm's name
    /* 0xCCA */ char unk_CCA[0x2];
    /* 0xCCC */ u8 unk_308;  // mm's name, after its offset there
    /* 0xCCD */ u8 unk_309;  // mm's name
    /* 0xCCE */ s16 unk_30A; // mm's name
    /* 0xCD0 */ char unk_CD0[0x4];
    /* 0xCD4 */ f32 unk_310; // mm's name
    /* 0xCD8 */ char unk_CD8[0x30];
    /* 0xD08 */ EnGgStruct unk_344;
} EnGg; // size = 0xD60, the profile's

typedef enum EnGgAnimation {
    ENGG_ANIM_0 = 0,
    ENGG_ANIM_4 = 4,
    ENGG_ANIM_11 = 11,
    ENGG_ANIM_12,
    ENGG_ANIM_13,
    ENGG_ANIM_14,
    ENGG_ANIM_16 = 16 // MM3D's
} EnGgAnimation;

#define ENGG_SKEL_ANIM_IDLE 18 // object_gg_Anim_00F578's index in the object

extern DamageTable D_0079A6D8;
extern CollisionCheckInfoInit2 D_00676878;
extern ColliderCylinderInit D_00676840;
extern struct AnimationInfo D_00676884[];

void FUN_0024383c(EnGg* self, PlayState* play);  // 0x24383C
void func_80B35250(EnGg* self);                  // 0x3221F0
void func_80B352A4(EnGg* self, PlayState* play); // 0x321FD4

#ifdef __cplusplus
}
#endif

#endif
