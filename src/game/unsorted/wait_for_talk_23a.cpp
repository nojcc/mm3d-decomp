/* armcc 5.04 b82 matched TU. */
/* FUN_0029acd4 (0x29ACD4): waits for the player to talk, then shows message 0x23A. Written from the game's code. */
#include "global.h"

typedef struct Unk29ACD4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ void* actionFunc;
} Unk29ACD4;

extern "C" {

void FUN_0029acd4(Unk29ACD4* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play)) {
        Message_StartTextbox(play, 0x23A, &self->actor);
        self->actionFunc = (void*)FUN_003b52f0;
    } else if (self->actor.isLockedOn != 0) {
        Actor_OfferTalkNearColChkInfoCylinder(&self->actor, play);
    }
    FUN_003dc818(self, play);
}
}
