/* armcc 5.04 b82 matched TU. */
/* FUN_002fe044 (0x2FE044): starts the animation 9, sets the function at +0x1F8 and clears the halfword at +0x200.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk2FE044Func)(struct Unk2FE044*, PlayState*);

typedef struct Unk2FE044 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk2FE044Func actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ s16 unk_200;
    /* 0x202 */ char unk_202[0x46];
    /* 0x248 */ SkelAnime skelAnime;
} Unk2FE044;

extern "C" {

void FUN_002fe044(Unk2FE044* self) {
    self->actionFunc = FUN_0055b558;
    FUN_00515538(&self->skelAnime, (AnimationHeader*)9, -5.0f);
    self->unk_200 = 0;
}
}
