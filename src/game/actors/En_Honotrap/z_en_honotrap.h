// The flame-spitting eye statue. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Honotrap/z_en_honotrap.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HONOTRAP_H
#define MM3D_Z_EN_HONOTRAP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHonotrap;

typedef void (*EnHonotrapActionFunc)(struct EnHonotrap*, PlayState*);

#define HONOTRAP_EYE_OPEN 0
#define HONOTRAP_EYE_SHUT 3
#define HONOTRAP_TYPE_EYE 0
#define HONOTRAP_TYPE_FLAME_MOVE 1
#define HONOTRAP_TYPE_EYE_MUTI_FLAME 3
#define HONOTRAP_TYPE_FLAME_GROUP 4

#define HONOTRAP_AT_ACTIVE (1 << 0)
#define HONOTRAP_AC_ACTIVE (1 << 1)
#define HONOTRAP_OC_ACTIVE (1 << 2)

// mm's anonymous struct of tris and elements, named (armcc takes anonymous structs only in --gnu mode).
typedef struct EnHonotrapTrisCollider {
    /* 0x00 */ ColliderTris tris;
    /* 0x20 */ ColliderTrisElement elements[2];
} EnHonotrapTrisCollider; // size = 0xD8

typedef union EnHonotrapCollider {
    /* 0x00 */ ColliderTris tris;
    /* 0x00 */ EnHonotrapTrisCollider trisWithElements;
    /* 0x00 */ ColliderCylinder cyl;
} EnHonotrapCollider; // size = 0xD8

typedef struct EnHonotrap {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnHonotrapActionFunc actionFunc;
    /* 0x1FC */ EnHonotrapCollider collider;
    /* 0x2D4 */ s16 timer;
    /* 0x2D6 */ s16 eyeState;
    /* 0x2D8 */ s16 unk2D8; // mm's unk224
    /* 0x2DA */ char unk_2DA[0x2];
    /* 0x2DC */ Vec3f targetPos;
    /* 0x2E8 */ f32 speedMod;
    /* 0x2EC */ char unk_2EC[0x88];
    /* 0x374 */ void* model;                // MM3D's
    /* 0x378 */ struct ModelPair* pairs[6]; // MM3D's
    /* 0x390 */ u8 colChkFlags;             // HONOTRAP_*_ACTIVE
} EnHonotrap;

void EnHonotrap_SetupEyeIdle2(EnHonotrap* self);               // 0x3ECCF4
void EnHonotrap_EyeIdle2(EnHonotrap* self, PlayState* play);   // 0x2D2884
void EnHonotrap_EyeIdle(EnHonotrap* self, PlayState* play);    // 0x2AE750
void EnHonotrap_EyeOpen(EnHonotrap* self, PlayState* play);    // 0x2AE67C
void EnHonotrap_EyeAttack(EnHonotrap* self, PlayState* play);  // 0x2AE648
void EnHonotrap_EyeOpen2(EnHonotrap* self, PlayState* play);   // 0x2D27C0
void EnHonotrap_EyeAttack2(EnHonotrap* self, PlayState* play); // 0x2D278C
void EnHonotrap_EyeClose(EnHonotrap* self, PlayState* play);   // 0x2D293C
void EnHonotrap_EyeClose2(EnHonotrap* self, PlayState* play);  // 0x314FCC
void EnHonotrap_SetupEyeIdle(EnHonotrap* self);                // 0x3C1948
void EnHonotrap_FlameGrow(EnHonotrap* self, PlayState* play);  // 0x2D23A8
void EnHonotrap_FlameDrop(EnHonotrap* self, PlayState* play);  // 0x2ADD70

void EnHonotrap_FlameMove(EnHonotrap* self, PlayState* play);   // 0x2ADEE0
void EnHonotrap_FlameVanish(EnHonotrap* self, PlayState* play); // 0x2D2330
void EnHonotrap_Destroy(Actor* thisx, PlayState* play);         // 0x428794

#ifdef __cplusplus
}
#endif

#endif
