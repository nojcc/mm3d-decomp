/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Shn/z_en_shn.c: func_80AE6704, which the
 * actor's Update (0x3A6A80, the update slot of the profile at 0x683274) sets as its message script's callback
 * (0x3A6C10, 0x3A6C24). `this` is `self`. MM3D also clears play->unk_C535 (0x289CCC). sPictographFlags holds mm's
 * values (0x68325C). */
#include "game/actors/En_Shn/z_en_shn.h"

extern "C" {

s32 func_80AE6704(Actor* thisx, PlayState* play) {
    static s32 sPictographFlags[] = {
        PICTO_VALID_0,      PICTO_VALID_MONKEY,    PICTO_VALID_BIG_OCTO,
        PICTO_VALID_TINGLE, PICTO_VALID_DEKU_KING, PICTO_VALID_IN_SWAMP,
    };
    EnShn* self = (EnShn*)thisx;
    s32 ret = 0;

    switch (self->unk_2C6) {
        case 0:
            if (!CHECK_QUEST_ITEM(QUEST_PICTOGRAPH)) {
                self->unk_2C6 = 6;
                ret = 1;
            } else {
                self->unk_2C6++;
            }
            break;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (Snap_CheckFlag(sPictographFlags[self->unk_2C6])) {
                self->unk_2C6 = 6;
                ret = 1;
                REMOVE_QUEST_ITEM(QUEST_PICTOGRAPH);
            } else {
                self->unk_2C6++;
            }
            break;

        case 6:
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_90_40);
            Player_SetCsActionWithHaltedActors(play, thisx, PLAYER_CSACTION_WAIT);
            play->nextEntrance = ENTRANCE(SOUTHERN_SWAMP_POISONED, 6);
            gCommonData.nextCutsceneIndex = 0;
            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_WHITE;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE_SLOW;
            self->unk_2C6++;
            break;

        default:
            break;
    }
    return ret;
}
}
