/* armcc 5.04 b82 matched TU. */
/* FUN_00299988 (0x299988): when its timer is out starts the clock and leaves for the entrance 0x9C20. FUN_002999ec
 * (0x2999EC): when no rupees are left to count plays its sound and leaves for the entrance 0x9C10. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk299988 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x522];
    /* 0x71A */ s16 timer;
} Unk299988;

extern "C" {

void FUN_00299988(Unk299988* self, PlayState* play) {
    self->timer--;
    if (self->timer == 0) {
        Environment_StartTime();
        play->nextEntrance = 0x9C20;
        play->transitionType = 64;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = 64;
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}

void FUN_002999ec(void* self, PlayState* play) {
    if (gCommonData.save.rupeeAccumulator == 0) {
        FUN_0026991c((void*)0x1000038);
        play->nextEntrance = 0x9C10;
        play->transitionType = 64;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = 64;
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}
}
