/* armcc 5.04 b82 matched TU. */
/* FUN_00362894 (0x362894): leaves for entrance 0x6400. FUN_0049fe9c (0x49FE9C): leaves for entrance 0x6400.
 * FUN_0039c884 (0x39C884): leaves for entrance 0x68D0. FUN_0050392c (0x50392C): leaves for the entrance 0x6400 with
 * the cutscene 0xFFF3 and does nothing after. Written from the game's code. */
#include "global.h"

typedef struct Unk362894 {
    /* 0x0 */ Actor actor;
} Unk362894;

typedef struct Unk50392C {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xD04];
    /* 0xEFC */ void* actionFunc;
} Unk50392C;

extern "C" {

void FUN_00362894(Actor* thisx, PlayState* play) {
    play->nextEntrance = 0x6400;
    gCommonData.nextCutsceneIndex = 0xFFF5;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 64;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 2;
}

void FUN_0049fe9c(Actor* thisx, PlayState* play) {
    play->nextEntrance = 0x6400;
    gCommonData.nextCutsceneIndex = 0xFFF0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 64;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 2;
}

void FUN_0039c884(Actor* thisx, PlayState* play) {
    play->nextEntrance = 0x68D0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 80;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 3;
}

#ifdef NON_MATCHING
// 17 words off. It matches with the exit set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_0050392c(Unk50392C* self, PlayState* play) {
    play->nextEntrance = 0x6400;
    gCommonData.nextCutsceneIndex = 0xFFF3;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = 72;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = 72;
    play->unk_10EF4 = 4;
    self->actionFunc = (void*)FUN_004c4840;
}
#endif
}
