/* armcc 5.04 b82 matched TU. */
/* FUN_0057bbe8 (0x57BBE8): gives its item: a heart piece the first time, then a purple rupee. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk57BBE8ActionFunc)(struct Unk57BBE8* self, PlayState* play);

typedef struct Unk57BBE8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x568];
    /* 0x760 */ u16 stateFlags;
    /* 0x762 */ char unk_762[0xF2];
    /* 0x854 */ Unk57BBE8ActionFunc actionFunc;
} Unk57BBE8;

extern "C" {

void FUN_0057bbe8(Unk57BBE8* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = FUN_00587078;
        self->actor.flags |= 0x10000;
        self->stateFlags |= 0x10;
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, -1);
    } else {
        self->stateFlags |= 8;
        if (func_001F3D5C(57) == 57) {
            Actor_OfferGetItem(&self->actor, play, 186, 10000.0f, 50.0f);
        } else {
            Actor_OfferGetItem(&self->actor, play, 127, 10000.0f, 50.0f);
        }
    }
}
}
