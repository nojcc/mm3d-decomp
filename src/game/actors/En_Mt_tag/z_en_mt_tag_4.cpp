/* armcc 5.04 b82 matched TU. */
/* EnMttag_ExitRace (0x520BCC): leaves the race for the entrance 0xD020, and closes the message. Written from the game's
 * code. */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"

extern "C" {

s32 EnMttag_ExitRace(PlayState* play, s32 transitionType, s32 nextTransitionType) {
    gCommonData.save.equipment.buttonItems[gCommonData.save.playerForm == 4 ? 0 : gCommonData.save.playerForm][0] = 77;
    play->nextEntrance = 0xD020;
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(33, 0x80))) {
        gCommonData.nextCutsceneIndex = 0xFFF0;
    } else {
        gCommonData.nextCutsceneIndex = 0;
    }
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = transitionType;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = nextTransitionType;
    Message_CloseTextbox(play);
    return true;
}
}
