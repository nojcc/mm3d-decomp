/* armcc 5.04 b82 matched TU. */
/* FUN_0045a318 (0x45A318): runs the function the table at D_0067A170 gives for bits 4 to 7 of the actor's params, then
 * FUN_001fd148 on the skeleton at +0x1FC. Written from the game's code. */
#include "global.h"

typedef struct Unk45A318 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
} Unk45A318;

extern "C" {

extern void (*D_0067A170[])(Unk45A318* self, PlayState* play);

void FUN_0045a318(Unk45A318* self, PlayState* play) {
    D_0067A170[(self->actor.params >> 4) & 0xF](self, play);
    FUN_001fd148(&self->skelAnime);
}
}
