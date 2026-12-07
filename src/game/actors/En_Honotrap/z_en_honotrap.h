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
#define HONOTRAP_TYPE_FLAME_MOVE 1
#define HONOTRAP_TYPE_FLAME_GROUP 4

typedef struct EnHonotrap {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnHonotrapActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0xD8];
    /* 0x2D4 */ s16 timer;
    /* 0x2D6 */ s16 eyeState;
    /* 0x2D8 */ s16 unk2D8; // mm's unk224
} EnHonotrap;

void EnHonotrap_SetupEyeIdle2(EnHonotrap* self);               // 0x3ECCF4
void EnHonotrap_EyeIdle2(EnHonotrap* self, PlayState* play);   // 0x2D2884
void EnHonotrap_EyeIdle(EnHonotrap* self, PlayState* play);    // 0x2AE750
void EnHonotrap_EyeOpen(EnHonotrap* self, PlayState* play);    // 0x2AE67C
void EnHonotrap_EyeAttack(EnHonotrap* self, PlayState* play);  // 0x2AE648
void EnHonotrap_EyeOpen2(EnHonotrap* self, PlayState* play);   // 0x2D27C0
void EnHonotrap_EyeAttack2(EnHonotrap* self, PlayState* play); // 0x2D278C

#ifdef __cplusplus
}
#endif

#endif
