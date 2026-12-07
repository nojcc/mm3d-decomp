// The Dinolfos actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DINOFOS_H
#define MM3D_Z_EN_DINOFOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DINOFOS_COLLIDER_FIRE_START_INDEX 6

struct EnDinofos;

typedef void (*EnDinofosActionFunc)(struct EnDinofos*, PlayState*);

typedef struct EnDinofos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x824];
    /* 0xAA4 */ EnDinofosActionFunc actionFunc;
    /* 0xAA8 */ char unk_AA8[0x3];
    /* 0xAAB */ u8 isDodgingGoronPound;
    /* 0xAAC */ s16 targetRotY;
    /* 0xAAE */ s16 headRotY;
    /* 0xAB0 */ union { // multi-use timer
        s16 timer1;
        s16 attackTimer;
        s16 actionTimer;
        s16 isJumpingBackward;
    };
    /* 0xAB2 */ union { // second multi-use timer
        s16 timer2;
        s16 idleTimer;
    };
    /* 0xAB4 */ char unk_AB4[0xB8];
    /* 0xB6C */ Vec3f jawPos; // mm's bodyPartsPos[DINOFOS_BODYPART_JAW]
    /* 0xB78 */ char unk_B78[0xC];
    /* 0xB84 */ ColliderJntSph bodyAndFireCollider;
    /* 0xBA4 */ ColliderJntSphElement bodyAndFireColliderElements[9];
    /* 0xE74 */ ColliderQuad knifeCollider;
} EnDinofos;

#define DINOFOS_COLLIDER_FIRE_START_INDEX 6
#define NA_SE_EN_DODO_J_FIRE 0x100046A // MM3D's id, flag folded in

// mm's gDinolfosJumpAnim and gDinolfosAttackAnim, indices
#define EN_DINOFOS_ANIM_JUMP ((struct AnimationHeader*)5)
#define EN_DINOFOS_ANIM_ATTACK ((struct AnimationHeader*)6)
#define EN_DINOFOS_ANIM_FIRE_START ((struct AnimationHeader*)2) // mm's gDinolfosFireStartAnim

void EnDinofos_ChooseAction(EnDinofos* self, PlayState* play);     // 0x46B040
void EnDinofos_JumpSlash(EnDinofos* self, PlayState* play);        // 0x2A6B8C
void EnDinofos_SetupLand(EnDinofos* self);                         // 0x300434
void EnDinofos_StartBreatheFire(EnDinofos* self, PlayState* play); // 0x33704C
void EnDinofos_Land(EnDinofos* self, PlayState* play);             // 0x55C1E4

void EnDinofos_EndBreatheFire(EnDinofos* self, PlayState* play); // 0x2C2DF4
void EnDinofos_BreatheFire(EnDinofos* self, PlayState* play);    // 0x5583D0

#ifdef __cplusplus
}
#endif

#endif
