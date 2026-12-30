// The Carnivorous Lily Pad. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Raf/z_en_raf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAF_H
#define MM3D_Z_EN_RAF_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

// mm's enums (z_en_raf.c)
typedef enum CarnivorousLilyAnimation {
    /* 0 */ CARNIVOROUS_LILY_ANIM_IDLE,
    /* 1 */ CARNIVOROUS_LILY_ANIM_CLOSE,
    /* 2 */ CARNIVOROUS_LILY_ANIM_CHEW,
    /* 3 */ CARNIVOROUS_LILY_ANIM_SPIT,
    /* 4 */ CARNIVOROUS_LILY_ANIM_CONVULSE,
    /* 5 */ CARNIVOROUS_LILY_ANIM_DEATH,
    /* 6 */ CARNIVOROUS_LILY_ANIM_MAX
} CarnivorousLilyAnimation;

typedef enum CarnivorousLilyAction {
    /* 0 */ CARNIVOROUS_LILY_ACTION_IDLE,
    /* 1 */ CARNIVOROUS_LILY_ACTION_GRAB,
    /* 2 */ CARNIVOROUS_LILY_ACTION_CHEW,
    /* 3 */ CARNIVOROUS_LILY_ACTION_THROW,
    /* 4 */ CARNIVOROUS_LILY_ACTION_EXPLODE,
    /* 5 */ CARNIVOROUS_LILY_ACTION_CONVULSE,
    /* 6 */ CARNIVOROUS_LILY_ACTION_DISSOLVE,
    /* 7 */ CARNIVOROUS_LILY_ACTION_DORMANT
} CarnivorousLilyAction;

typedef enum CarnivorousLilyGrabTarget {
    /* 0 */ CARNIVOROUS_LILY_GRAB_TARGET_PLAYER,
    /* 1 */ CARNIVOROUS_LILY_GRAB_TARGET_EXPLOSIVE,
    /* 2 */ CARNIVOROUS_LILY_GRAB_TARGET_GORON_PLAYER
} CarnivorousLilyGrabTarget;

typedef enum CarnivorousLilyPetalScaleType {
    /* 0 */ CARNIVOROUS_LILY_PETAL_SCALE_TYPE_DEAD,
    /* 1 */ CARNIVOROUS_LILY_PETAL_SCALE_TYPE_GRAB,
    /* 2 */ CARNIVOROUS_LILY_PETAL_SCALE_TYPE_CHEW,
    /* 3 */ CARNIVOROUS_LILY_PETAL_SCALE_TYPE_IDLE_OR_THROW
} CarnivorousLilyPetalScaleType;

struct EnRaf;

typedef void (*EnRafActionFunc)(struct EnRaf*, PlayState*);

typedef struct EnRaf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ Unk63A514 skelAnime;
    /* 0x26C */ char unk_26C[0x544];
    /* 0x7B0 */ EnRafActionFunc actionFunc;
    /* 0x7B4 */ char unk_7B4[0x84];
    /* 0x838 */ Vec3f unk_838[1]; // limb scales, by limb; how many is not known
    /* 0x844 */ char unk_844[0x78];
    /* 0x8BC */ Vec3s chewLimbRot[11];
    /* 0x8FE */ s16 grabTarget;
    /* 0x900 */ char unk_900[0x4];
    /* 0x904 */ f32 animEndFrame;
    /* 0x908 */ f32 chewScale;
    /* 0x90C */ char unk_90C[0xC];
    /* 0x918 */ u16 timer;
    /* 0x91A */ char unk_91A[0x4];
    /* 0x91E */ s16 unk_91E; // FUN_00521eb8's wait
    /* 0x920 */ char unk_920[0x6];
    /* 0x926 */ s16 petalScaleType;
    /* 0x928 */ s16 chewCount;
    /* 0x92A */ s16 action;
    /* 0x92C */ char unk_92C[0x8];
    /* 0x934 */ ColliderCylinder collider;
} EnRaf;

void EnRaf_ChangeAnim(EnRaf* self, s32 animIndex); // 0x2F6394
void FUN_00521eb8(EnRaf* self, PlayState* play);   // 0x521EB8
void FUN_0056bbd4(EnRaf* self, PlayState* play);   // 0x56BBD4

void FUN_002f910c(EnRaf* self, PlayState* play); // 0x2F910C, mm's EnRaf_Explode
void FUN_00559398(EnRaf* self, PlayState* play); // 0x559398, mm's EnRaf_Throw
void FUN_0055e05c(EnRaf* self, PlayState* play); // 0x55E05C, mm's EnRaf_Chew
void EnRaf_Grab(EnRaf* self, PlayState* play);   // 0x563128
void EnRaf_SetupChew(EnRaf* self);               // inlined where the game uses it (symbols/removed.csv)

extern s32 D_0062501C[]; // 0x0062501C: the limbs FUN_00521eb8 sets back

#ifdef __cplusplus
}
#endif

#endif
