/* armcc 5.04 b82 matched TU. */
/* FUN_002e3fe4 (0x2E3FE4): leaves for the entrance 0x54D0 when its state is 3, else for 0x6480. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2E3FE4 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC62];
    /* 0xE5A */ u16 state;
} Unk2E3FE4;

extern "C" {

void FUN_002e3fe4(Unk2E3FE4* self, PlayState* play) {
    if (self->state == 3) {
        play->nextEntrance = 0x54D0;
    } else {
        play->nextEntrance = 0x6480;
    }
    gCommonData.nextCutsceneIndex = 0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->unk_C535 = 0;
    play->transitionType = 2;
    gCommonData.nextTransitionType = 2;
}
}
