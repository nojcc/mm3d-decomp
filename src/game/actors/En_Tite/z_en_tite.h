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

struct EnTite;

typedef void (*EnTiteActionFunc)(struct EnTite*, PlayState*);

typedef struct EnTite {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x414];
    /* 0x694 */ EnTiteActionFunc actionFunc;
    /* 0x698 */ u8 unk_2B8;
    /* 0x69A */ char unk_69A[0x2];
    /* 0x69C */ s16 unk_2BC;
    /* 0x69E */ char unk_69E[0xEA];
    /* 0x788 */ ColliderCylinder collider;
} EnTite;

#define ENTITE_ANIM_00083C ((struct AnimationHeader*)4) // mm's object_tite_Anim_00083C, an index
#define ENTITE_ANIM_000C70 ((struct AnimationHeader*)2) // mm's object_tite_Anim_000C70, an index

void func_80893A9C(EnTite* self, PlayState* play); // 0x4726FC
void func_80893ED4(EnTite* self);                  // 0x30B750
void func_808945EC(EnTite* self);                  // 0x44410C
void func_80894024(EnTite* self, PlayState* play); // 0x337C20
void func_80895738(EnTite* self, PlayState* play); // 0x2A6C50
void func_8089408C(EnTite* self, PlayState* play); // 0x2FDDF0
void func_8089484C(EnTite* self);                  // 0x33C728
void func_80894910(EnTite* self, PlayState* play); // 0x252E3C

#ifdef __cplusplus
}
#endif

#endif
