// Pamela's father. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hgo/z_en_hgo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HGO_H
#define MM3D_Z_EN_HGO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHgo;

typedef void (*EnHgoActionFunc)(struct EnHgo*, PlayState*);

#define PAMELAS_FATHER_HUMAN_LIMB_MAX 18

// MM3D's offsets.
typedef struct EnHgo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x4];
    /* 0x2DC */ EnHgoActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x4];
    /* 0x2E4 */ SkelJoint jointTable[PAMELAS_FATHER_HUMAN_LIMB_MAX];
    /* 0x68C */ SkelJoint morphTable[PAMELAS_FATHER_HUMAN_LIMB_MAX];
    /* 0xA34 */ char faceAnims[0x1F0]; // SkelAnime_SetFaceAnimations
    /* 0xC24 */ char unk_C24[0xC];
    /* 0xC30 */ s16 eyeIndex;
    /* 0xC32 */ s16 blinkTimer;
    /* 0xC34 */ s16 talkFlags;
    /* 0xC36 */ s16 isInCutscene;
    /* 0xC38 */ u16 textId;
    /* 0xC3A */ u16 cueId;
} EnHgo;

#define TALK_FLAG_NONE 0
#define TALK_FLAG_HAS_SPOKEN_WITH_HUMAN (1 << 0)
#define TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM (1 << 1)
#define TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK (1 << 2)

// The skeleton's animations, by index.
#define HGO_SKELANIM_ARMS_FOLDED ((struct AnimationHeader*)8) // mm's gPamelasFatherArmsFoldedAnim, in EnHgo_Init

typedef enum {
    /* 0 */ HGO_ANIM_ARMS_FOLDED
} EnHgoAnimation;

extern ColliderCylinderInit sEnHgoCylinderInit;      // 0x00678BC0, mm's sCylinderInit; not from C yet
extern CollisionCheckInfoInit2 sEnHgoColChkInfoInit; // 0x00678BF8, mm's sColChkInfoInit; not from C yet
extern struct AnimationInfo sEnHgoAnimationInfo[];   // 0x00678B18, mm's sAnimationInfo; not from C yet

void EnHgo_DefaultDialogueHandler(EnHgo* self, PlayState* play); // 0x2DF7E4
void EnHgo_Talk(EnHgo* self, PlayState* play);                   // 0x39B22C
void FUN_0026681c(EnHgo* self, PlayState* play); // mm's EnHgo_DoNothing; an empty function, one of many alike

#ifdef __cplusplus
}
#endif

#endif
