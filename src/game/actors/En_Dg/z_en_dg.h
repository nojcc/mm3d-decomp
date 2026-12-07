// A dog. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dg/z_en_dg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DG_H
#define MM3D_Z_EN_DG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDg;

typedef void (*EnDgActionFunc)(struct EnDg*, PlayState*);

typedef struct EnDg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDgActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x544];
    /* 0x7CC */ u16 dogFlags;
    /* 0x7CE */ s16 timer;
    /* 0x7D0 */ char unk_7D0[0xA];
    /* 0x7DA */ s16 attackTimer;
} EnDg;

#define DOG_FLAG_BOUNCED (1 << 3)

// The dog's animations, indices into sEnDgAnimationInfo; MM3D's table has one more entry before the jump attack
// than mm's (14 there).
typedef enum EnDgAnimation {
    /* 12 */ DOG_ANIM_WALK_BACKWARDS = 12,
    /* 15 */ DOG_ANIM_JUMP_ATTACK = 15
} EnDgAnimation;

extern struct AnimationInfoS sEnDgAnimationInfo[]; // 0x006733E8, mm's sAnimationInfo

void EnDg_ChangeAnim(SkelAnime* skelAnime, struct AnimationInfoS* animationInfo, s32 animIndex); // 0x530494
void EnDg_PlaySfxWalk(EnDg* self);                                                               // 0x2F3114
void EnDg_JumpAttack(EnDg* self, PlayState* play);                                               // 0x242494
void EnDg_BackAwayFromGoron(EnDg* self, PlayState* play);                                        // 0x31DFFC
void EnDg_ApproachPlayerToAttack(EnDg* self, PlayState* play);                                   // 0x265F20

#ifdef __cplusplus
}
#endif

#endif
