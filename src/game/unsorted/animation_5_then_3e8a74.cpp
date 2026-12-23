/* armcc 5.04 b82 matched TU. */
/* FUN_004ae908 (0x4AE908): starts the animation 5 and sets the function at +0x5E24 to FUN_003e8a74. Written from the
 * game's code. */
#include "global.h"

typedef void (*Unk443E5CFunc)(struct Unk443E5C*, PlayState*);

typedef struct Unk443E5C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x4B88];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0x1018];
    /* 0x5E24 */ Unk443E5CFunc actionFunc;
} Unk443E5C;

extern "C" {

void FUN_004ae908(Unk443E5C* self) {
    Animation_MorphToLoop(&self->skelAnime, (AnimationHeader*)5, 0.0f);
    self->actionFunc = FUN_003e8a74;
}
}
