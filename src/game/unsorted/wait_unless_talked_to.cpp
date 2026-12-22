/* armcc 5.04 b82 matched TU. */
/* FUN_003b8b84 (0x3B8B84): goes back to waiting unless the player talks to it. Written from the game's code. */
#include "global.h"

typedef void (*Unk3B8B84Func)(Unk3B8B84* self, PlayState* play);

struct Unk3B8B84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xE4];
    /* 0x2DC */ Unk3B8B84Func actionFunc;
    /* 0x2E0 */ char unk_2E0[0x798];
    /* 0xA78 */ u16 unk_A78;
}; // size = 0xA7C

extern "C" {

void FUN_003b8b84(Unk3B8B84* self, PlayState* play) {
    if (self->unk_A78 == 0) {
        Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play);
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, -1);
        if (!(self->actor.params & 1)) {
            self->actor.textId = 0;
        }
        self->actionFunc = FUN_002dd394;
    }
}
}
