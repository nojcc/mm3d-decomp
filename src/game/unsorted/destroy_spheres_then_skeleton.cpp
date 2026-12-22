/* armcc 5.04 b82 matched TU. */
/* FUN_0045e528 (0x45E528): destroys the sphere collider at +0x5D4 and, when the word at +0x5C4 is set, clears it and
 * runs FUN_001fd148 on the skeleton. Written from the game's code. */
#include "global.h"

typedef struct Unk45E528 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x340];
    /* 0x5C4 */ void* unk_5C4;
    /* 0x5C8 */ char unk_5C8[0xC];
    /* 0x5D4 */ ColliderJntSph collider;
} Unk45E528;

extern "C" {

void FUN_0045e528(Unk45E528* self, PlayState* play) {
    Collider_DestroyJntSph(play, &self->collider);
    if (self->unk_5C4 != NULL) {
        self->unk_5C4 = NULL;
        FUN_001fd148(&self->skelAnime);
    }
}
}
