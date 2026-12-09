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
    /* 0x7D0 */ char unk_7D0[0x2];
    /* 0x7D2 */ s16 index;
    /* 0x7D4 */ char unk_7D4[0x6];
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

typedef struct RacetrackDogInfo {
    /* 0x0 */ s16 color;  // The dog's color, which is used as an index into sBaseSpeeds
    /* 0x2 */ s16 index;  // The dog's index within sDogInfo
    /* 0x4 */ s16 textId; // The ID of the text to display when the dog is picked up
} RacetrackDogInfo;

extern RacetrackDogInfo sRacetrackDogInfo[]; // 0x00673350

#define ENDG_INDEX_RACETRACK_0 0
#define ENDG_INDEX_RACETRACK_13 13
#define ENDG_INDEX_ROMANI_RANCH 20
#define ENDG_INDEX_SWAMP_SPIDER_HOUSE 21

#define DOG_ANIM_WALK 1
#define DOG_ANIM_RUN 2

void EnDg_ChangeAnim(SkelAnime* skelAnime, struct AnimationInfoS* animationInfo, s32 animIndex); // 0x530494
void EnDg_IdleMove(EnDg* self, PlayState* play);                                                 // 0x242B6C
void EnDg_Talk(EnDg* self, PlayState* play);                                                     // 0x2DC340
void EnDg_SetupTalk(EnDg* self, PlayState* play);                                                // 0x2DC368
void EnDg_SetupIdleMove(EnDg* self, PlayState* play);                                            // 0x2F306C
void EnDg_PlaySfxWalk(EnDg* self);                                                               // 0x2F3114
void EnDg_JumpAttack(EnDg* self, PlayState* play);                                               // 0x242494
void EnDg_BackAwayFromGoron(EnDg* self, PlayState* play);                                        // 0x31DFFC
void EnDg_ApproachPlayerToAttack(EnDg* self, PlayState* play);                                   // 0x265F20

#ifdef __cplusplus
}
#endif

#endif
