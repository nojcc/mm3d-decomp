/* armcc 5.04 b82 matched TU. */
/* FUN_004c3d18 (0x4C3D18): plays a fanfare once it is spoken to, else offers to talk. Written from the game's code. */
#include "global.h"

typedef void (*Unk4C3D18ActionFunc)(struct Unk4C3D18* self, PlayState* play);

typedef struct Unk4C3D18 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x1200];
    /* 0x13F8 */ u16 stateFlags;
    /* 0x13FA */ char unk_13FA[0x26];
    /* 0x1420 */ Unk4C3D18ActionFunc actionFunc;
} Unk4C3D18;

extern "C" {

void FUN_004c3d18(Unk4C3D18* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Audio_PlayFanfare(0x1000045, 1);
        self->actionFunc = FUN_0028999c;
        self->stateFlags |= 0x40;
    } else {
        self->actor.textId = 0xBFE;
        self->actor.flags |= 0x10000;
        Actor_OfferTalkExchange(&self->actor, play, 600.0f, 100.0f, 0);
    }
}
}
