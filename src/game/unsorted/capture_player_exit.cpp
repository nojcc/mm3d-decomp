/* armcc 5.04 b82 matched TU. */
/* FUN_00257f1c (0x257F1C): mm's EnGe2_CapturePlayer: turns to its home angle, and when its timer is out leaves for the
 * entrance its parameters name. Written from the game's code. */
#include "global.h"

typedef struct Unk257F1C {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x60];
    /* 0x258 */ SkelAnime skelAnime;
    /* 0x2E4 */ char unk_2E4[0xA2C];
    /* 0xD10 */ s16 timer;
} Unk257F1C;

extern "C" {

void FUN_00257f1c(Unk257F1C* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x400, 0x100);
    if (self->timer > 0) {
        self->timer--;
    } else {
        if (play->setupExitList[(self->actor.params >> 4) & 0x1F] != play->nextEntrance) {
            play->nextEntrance = play->setupExitList[(self->actor.params >> 4) & 0x1F];
            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = 38;
            play->unk_C535 = 0;
            CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(80, 0x08));
        }
    }
}
}
