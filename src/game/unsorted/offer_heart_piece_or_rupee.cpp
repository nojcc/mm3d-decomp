/* armcc 5.04 b82 matched TU. */
/* FUN_0057bbe8 (0x57BBE8): gives its item: a heart piece the first time, then a purple rupee. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk57BBE8ActionFunc)(struct Unk57BBE8* self, PlayState* play);

typedef struct Unk57BBE8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x55C];
    /* 0x754 */ Vec3s headRot; // mm's EnHs
    /* 0x75A */ char unk_75A[0x6];
    /* 0x760 */ u16 stateFlags;
    /* 0x762 */ s16 stateTimer; // likewise
    /* 0x764 */ char unk_764[0xF0];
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

#ifdef NON_MATCHING
// FUN_005846a4 (0x5846A4), mm's func_80953180 (EnHs), by its texts and by FUN_0057bbe8, mm's func_80953098. 8 words
// off: two registers are the other way round (0x5846A4), and so are two stores of the inlined FUN_0057bbe8 (0x584774).
// MM3D's: text 0x3566 gives the item too, and FUN_00606b1c is called where mm sets msgLength to 0.
void FUN_005846a4(Unk57BBE8* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (Message_GetCurrentTextId()) {
            case 0x33F4:
            case 0x33F6:
                Message_CloseTextbox(play);
                self->actionFunc = FUN_00587078;
                break;

            case 0x33F7:
            case 0x3566:
                self->actor.flags &= ~0x10000;
                Message_CloseTextbox(play);
                self->actionFunc = FUN_0057bbe8;
                FUN_0057bbe8(self, play);
                break;

            case 0x33F9:
                self->actor.flags &= ~0x10000;
                Message_CloseTextbox(play);
                self->actionFunc = FUN_00587078;
                break;

            case 0x33F5:
                FUN_00606b1c(MessageMgr_Get()->window, 1);
                self->actionFunc = FUN_002cfbf8;
                self->stateTimer = 0;
                self->headRot.z = 0;
                self->stateFlags |= 4;
                break;

            default:
                Message_CloseTextbox(play);
                self->actionFunc = FUN_00587078;
                break;
        }
    }
}
#endif
}
