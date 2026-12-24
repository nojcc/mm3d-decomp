/* armcc 5.04 b82 matched TU. */
/* FUN_00311c68 (0x311C68): once talked to, moves to FUN_0058635c; else offers to talk to a player within 100 who
 * faces it. Written from the game's code. */
#include "global.h"

typedef struct Unk311C68 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x28];
    /* 0x220 */ void (*actionFunc)(struct Unk311C68* self, PlayState* play);
} Unk311C68;

extern "C" {

void FUN_00311c68(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    Unk311C68* self = (Unk311C68*)thisx;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_0058635c;
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x2600, play)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
