/* armcc 5.04 b82 matched TU. */
/* FUN_003ca67c (0x3CA67C): ends the race once 14 dogs are in, or 10 and the timer is out. Written from the game's code.
 */
#include "z_en_aob_01.h"

static inline s16 CountFinishedDogs(PlayState* play) {
    s16 count = 0;
    Actor* dog = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (dog != NULL) {
        if (dog->id == 0x17E && ((EnRacedog*)dog)->raceStatus == 3) {
            count++;
        }
        dog = dog->next;
    }
    return count;
}

static inline s32 IsRaceOver(EnAob01* self, PlayState* play) {
    s16 count = CountFinishedDogs(play);

    if (count >= 14) {
        return true;
    }
    if (count >= 10 && DECR(self->timer) == 0) {
        return true;
    }
    return false;
}

extern "C" {

void FUN_003ca67c(Actor* thisx, PlayState* play) {
    EnAob01* self = (EnAob01*)thisx;

    self->stateFlags |= ENAOB01_FLAG_5;
    if (IsRaceOver(self, play)) {
        if (FUN_0018eab8(0) != 0x1000041) {
            play->nextEntrance = 0x7C10;
            SET_EVENTINF_DOG_RACE_STATE(EVENTINF_DOG_RACE_STATE_ENDED);
            play->transitionType = TRANS_TYPE_64;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = 3;
            play->transitionTrigger = 20;
        }
    }
}
}
