/* armcc 5.04 b82 matched TU. */
/* FUN_00355fc0 (0x355FC0): offers to talk while the player is near. Written from the game's code. */
#include "global.h"

typedef struct Unk355FC0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xE4];
    /* 0x2DC */ void* action;
    /* 0x2E0 */ char unk_2E0[0x7A6];
    /* 0xA86 */ u16 unk_A86;
} Unk355FC0;

extern "C" {

void FUN_00355fc0(Unk355FC0* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, (GameState*)play)) {
        self->unk_A86 = 0;
        FUN_00333a50(self, play);
        self->action = (void*)FUN_003208fc;
    } else if (self->actor.xzDistToPlayer < 100.0f || self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
