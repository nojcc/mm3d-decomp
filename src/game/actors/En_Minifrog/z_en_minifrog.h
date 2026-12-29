// The frog choir’s frogs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Minifrog/z_en_minifrog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MINIFROG_H
#define MM3D_Z_EN_MINIFROG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMinifrog;

typedef void (*EnMinifrogActionFunc)(struct EnMinifrog*, PlayState*);

// MM3D's animations are indices into the skeleton's list: 0 is mm's gFrogJumpAnim; 1, MM3D's own, plays once
// while jumpState is 3 (EnMinifrog_SetChoirJumpState).
#define FROG_ANIM_JUMP ((struct AnimationHeader*)0)
#define FROG_ANIM_1 ((struct AnimationHeader*)1)

typedef enum {
    /* 0x00 */ FROG_YELLOW,
    /* 0x01 */ FROG_CYAN,
    /* 0x02 */ FROG_PINK,
    /* 0x03 */ FROG_BLUE,
    /* 0x04 */ FROG_WHITE,
    /* 0xFF */ FROG_NONE = 0xFF
} FrogType;

typedef struct EnMinifrog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA10];
    /* 0xC94 */ EnMinifrogActionFunc actionFunc;
    /* 0xC98 */ struct EnMinifrog* frog;
    /* 0xC9C */ s16 frogIndex;
    /* 0xC9E */ s16 jumpState;
    /* 0xCA0 */ s16 timer;
    /* 0xCA2 */ u16 flags; // 0x400 is MM3D's own
} EnMinifrog;

void EnMinifrog_Jump(EnMinifrog* self);                                   // 0x248030
void EnMinifrog_NextFrogReturned(EnMinifrog* self, PlayState* play);      // 0x4D2F1C
void EnMinifrog_ContinueChoirCutscene(EnMinifrog* self, PlayState* play); // 0x445B6C
void EnMinifrog_YellowFrogDialog(EnMinifrog* self, PlayState* play);      // 0x383B18
void EnMinifrog_SetupNextFrogChoir(EnMinifrog* self, PlayState* play);    // 0x383910

static inline void EnMinifrog_TurnToMissingFrog(EnMinifrog* self) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 0x400);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

#ifdef __cplusplus
}
#endif

#endif
