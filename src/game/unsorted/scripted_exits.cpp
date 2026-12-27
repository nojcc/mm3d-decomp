/* armcc 5.04 b82 matched TU. */
/* FUN_00520b48 (0x520B48): the first time, halts the player and leaves for the entrance 0xBC30; returns 0.
 * FUN_0052d9bc (0x52D9BC): leaves for the entrance 0xA820 the first time and 0xA810 after, clears 90_40, starts the
 * clock and goes to FUN_0052dea0. func_80A50D40 (0x5315F4): halts the player and leaves for the entrance 0xC60 or
 * 0x8460 by eventInf[3], clearing 90_40 and the first bit of eventInf[5]. Written from the game's code. */
#include "global.h"

typedef struct Unk520B48 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xDB8];
    /* 0xFB0 */ s16 unk_FB0;
} Unk520B48;

typedef struct Unk52D9BC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ void* actionFunc;
} Unk52D9BC;

extern "C" {

#ifdef NON_MATCHING
// About 9 words off. It matches with the false it returns held in a local, which is steering (CONTRIBUTING section 6).
s32 FUN_00520b48(Unk520B48* self, PlayState* play) {
    if (self->unk_FB0 == 0) {
        Player_SetCsActionWithHaltedActors(play, &self->actor, 7);
        play->nextEntrance = 0xBC30;
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = 2;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = 6;
        self->unk_FB0++;
    }
    return false;
}
#endif

void FUN_0052d9bc(Unk52D9BC* self, PlayState* play) {
    if (gCommonData.save.eventInf[5] & 1) {
        play->nextEntrance = 0xA820;
        gCommonData.save.eventInf[5] &= (u8)~1;
    } else {
        play->nextEntrance = 0xA810;
    }
    gCommonData.nextCutsceneIndex = 0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 3;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 3;
    self->actionFunc = (void*)FUN_0052dea0;
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(90, 0x40));
    Environment_StartTime();
}

s32 func_80A50D40(Actor* actor, PlayState* play) {
    Player_SetCsActionWithHaltedActors(play, actor, 7);
    play->nextEntrance = (gCommonData.save.eventInf[3] & 0x20) ? 0xC60 : 0x8460;
    gCommonData.nextCutsceneIndex = 0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 3;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 7;
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(90, 0x40));
    gCommonData.save.eventInf[5] &= (u8)~1;
    return true;
}
}
