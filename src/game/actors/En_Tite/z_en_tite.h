// The Tektite actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tite/z_en_tite.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TITE_H
#define MM3D_Z_EN_TITE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnTiteParam {
    /* -4 */ ENTITE_MINUS_4 = -4,
    /* -3 */ ENTITE_MINUS_3,
    /* -2 */ ENTITE_MINUS_2,
    /* -1 */ ENTITE_MINUS_1,
    /*  0 */ ENTITE_MINUS_0
} EnTiteParam;

#define ENTITE_BODYPART_MAX 9

struct EnTite;

typedef void (*EnTiteActionFunc)(struct EnTite*, PlayState*);

typedef struct EnTite {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x414];
    /* 0x694 */ EnTiteActionFunc actionFunc;
    /* 0x698 */ u8 unk_2B8;
    /* 0x699 */ u8 unk_2B9;
    /* 0x69A */ char unk_69A[0x1];
    /* 0x69B */ u8 drawDmgEffType;
    /* 0x69C */ s16 unk_2BC;
    /* 0x69E */ char unk_69E[0x6];
    /* 0x6A4 */ f32 drawDmgEffAlpha;
    /* 0x6A8 */ char unk_6A8[0x8];
    /* 0x6B0 */ Vec3f bodyPartsPos[ENTITE_BODYPART_MAX];
    /* 0x71C */ char unk_71C[0x6C];
    /* 0x788 */ ColliderCylinder collider;
} EnTite;

#define ENTITE_ANIM_00083C ((struct AnimationHeader*)4) // mm's object_tite_Anim_00083C, an index
#define ENTITE_ANIM_000C70 ((struct AnimationHeader*)2) // mm's object_tite_Anim_000C70, an index
#define ENTITE_ANIM_0012E4 ((struct AnimationHeader*)0) // mm's object_tite_Anim_0012E4, an index
#define ENTITE_ANIM_0004F8 ((struct AnimationHeader*)6) // mm's object_tite_Anim_0004F8, an index
#define ENTITE_ANIM_00069C ((struct AnimationHeader*)5) // mm's object_tite_Anim_00069C, an index
#define ENTITE_ANIM_000A14 1                            // mm's object_tite_Anim_000A14, the index FUN_00512ba4 takes
// The animation func_80894B2C plays (FUN_00515538, a 4-frame morph) where mm loops object_tite_Anim_0012E4.
#define ENTITE_ANIM_3 ((struct AnimationHeader*)3)

// mm's D_80896B44, the dust's acceleration; MM3D keeps it in .bss (initialised at run time).
extern Vec3f D_80896B44; // 0x79B9E4

void func_80893A9C(EnTite* self, PlayState* play); // 0x4726FC
void func_80893ED4(EnTite* self);                  // 0x30B750
void func_808945EC(EnTite* self);                  // 0x44410C
void func_80894024(EnTite* self, PlayState* play); // 0x337C20
void func_80895738(EnTite* self, PlayState* play); // 0x2A6C50
void func_8089408C(EnTite* self, PlayState* play); // 0x2FDDF0
void func_8089484C(EnTite* self);                  // 0x33C728
void func_80894910(EnTite* self, PlayState* play); // 0x252E3C
void func_80893BCC(EnTite* self, PlayState* play); // 0x41A11C
void func_80895020(EnTite* self, PlayState* play); // 0x2F94BC
void func_80895640(EnTite* self, PlayState* play); // 0x252B04
void func_80893F30(EnTite* self, PlayState* play); // 0x56C4A0
void func_80894E0C(EnTite* self, PlayState* play); // 0x564F88
void func_808942B4(EnTite* self, PlayState* play); // 0x55A59C
void func_80894BC8(EnTite* self, PlayState* play); // 0x2784B8
void func_808945B4(EnTite* self, PlayState* play); // 0x2513DC
void func_80894638(EnTite* self, PlayState* play); // 0x33BA04
void func_80895E28(EnTite* self, PlayState* play); // 0x2C7974

#ifdef __cplusplus
}
#endif

#endif
