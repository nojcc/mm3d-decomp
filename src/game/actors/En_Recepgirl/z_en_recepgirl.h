// The Mayor's receptionist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Recepgirl/z_en_recepgirl.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RECEPGIRL_H
#define MM3D_Z_EN_RECEPGIRL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRecepgirl;

typedef void (*EnRecepgirlActionFunc)(struct EnRecepgirl*, PlayState*);

#define ENRECEPGIRL_GET_SWITCH_FLAG(thisx) ((thisx)->params)

// MM3D's animations are indices in the skeleton's list; mm's object_bg_Anim_* by index.
#define ENRECEPGIRL_ANIM_000968 ((struct AnimationHeader*)0)
#define ENRECEPGIRL_ANIM_001384 ((struct AnimationHeader*)2)
#define ENRECEPGIRL_ANIM_009890 ((struct AnimationHeader*)3)
#define ENRECEPGIRL_ANIM_00A280 ((struct AnimationHeader*)5)
#define ENRECEPGIRL_ANIM_00AD98 ((struct AnimationHeader*)6)

typedef struct EnRecepgirl {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x960];
    /* 0xBE0 */ EnRecepgirlActionFunc actionFunc;
    /* 0xBE4 */ Vec3s headRot;
    /* 0xBEA */ u8 eyeTexIndex;
} EnRecepgirl;

void EnRecepgirl_SetupWait(EnRecepgirl* self);             // 0x30C31C
void EnRecepgirl_Wait(EnRecepgirl* self, PlayState* play); // 0x5701B8
void EnRecepgirl_Talk(EnRecepgirl* self, PlayState* play); // 0x569734
void EnRecepgirl_Update(Actor* thisx, PlayState* play);    // 0x4A47B4

#ifdef __cplusplus
}
#endif

#endif
