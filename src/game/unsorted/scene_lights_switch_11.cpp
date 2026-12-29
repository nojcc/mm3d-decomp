/* armcc 5.04 b82 matched TU. */
/* FUN_003ed474 (0x3ED474): the update of scene configuration 10 (D_0069B098, 0x69B13C). In room 9 switch 11 turns on
 * light setting 12, and the week event 12_01 picks what light settings 13 and 15 are blended with. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_003ed474(PlayState* play, void* room, s32 isCurrent) {
    if ((play->prevRoomNum < 0) && (*(s8*)room == 9) && (play->lightSettingOverride == LIGHT_SETTING_OVERRIDE_NONE) &&
        Flags_GetSwitch(play, 11)) {
        play->lightSettingOverride = 12;
        play->lightBlendOverride = LIGHT_BLEND_OVERRIDE_NONE;
        play->lightBlendRateOverride = 12; // mm's envCtx.lightBlendRateOverride
    }
    if (isCurrent) {
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(12, 0x01))) {
            FUN_00246398((EnvironmentContext*)play->unk_86B0, 13, 14, 0.5f);
            FUN_00246398((EnvironmentContext*)play->unk_86B0, 15, 2, 0.5f);
        } else {
            FUN_00246398((EnvironmentContext*)play->unk_86B0, 13, 18, 0.5f);
            FUN_00246398((EnvironmentContext*)play->unk_86B0, 15, 19, 0.5f);
        }
        FUN_00502c14(play);
    }
}
}
