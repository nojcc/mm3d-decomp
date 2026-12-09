// Judo and Marilla, the Rosa sisters. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rz/z_en_rz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RZ_H
#define MM3D_Z_EN_RZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRz;

typedef void (*EnRzActionFunc)(struct EnRz*, PlayState*);

typedef struct EnRz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7E4];
    /* 0x9DC */ ColliderCylinder collider;
    /* 0xA34 */ char unk_A34[0x4];
    /* 0xA38 */ s16 eyeIndex;
    /* 0xA3A */ s16 blinkTimer;
    /* 0xA3C */ Vec3f shadowPos;
    /* 0xA48 */ char unk_A48[0x2];
    /* 0xA4A */ u16 animIndex;
    /* 0xA4C */ s16 timer;
    /* 0xA4E */ u16 cueType;
    /* 0xA50 */ u16 cueId;
    /* 0xA52 */ char unk_A52[0x6];
    /* 0xA58 */ EnRzActionFunc actionFunc;
} EnRz;

#define EN_RZ_GET_SISTER(thisx) ((thisx)->params & 0x8000)
#define EN_RZ_JUDO 0 // in red

#define EN_RZ_ANIM_STANDING 1
#define EN_RZ_ANIM_APPLAUDING 4
#define EN_RZ_ANIM_ON_KNEES 5
#define EN_RZ_ANIM_LINK_DANCE 10

#define NA_SE_EV_CLAPPING_2P 0x10003EE // SFX_FLAG folded in

void EnRz_ChangeAnim(PlayState* play, EnRz* self, s16 animIndex, s32 animMode, f32 morphFrames); // 0x419424
s32 func_80BFBE70(EnRz* self, PlayState* play);                                                  // 0x54A280

#ifdef __cplusplus
}
#endif

#endif
