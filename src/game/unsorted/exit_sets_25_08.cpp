/* armcc 5.04 b82 matched TU. */
/* FUN_00343004 (0x343004): once its timer is out, takes the exit of its parameters and sets week event 25 0x08. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk343004 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x56A];
    /* 0x762 */ s16 timer;
    /* 0x764 */ char unk_764[0xF0];
    /* 0x854 */ void* actionFunc;
} Unk343004;

extern "C" {

void FUN_00343004(Actor* thisx, PlayState* play) {
    Unk343004* self = (Unk343004*)thisx;

    if (DECR(self->timer) != 0) {
        return;
    }
    play->nextEntrance = play->setupExitList[thisx->params & 0xF];
    play->transitionTrigger = TRANS_TRIGGER_START;
    SET_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(25, 0x08));
    self->actionFunc = (void*)FUN_00540f5c;
}
}
