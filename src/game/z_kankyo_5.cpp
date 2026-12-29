/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * FUN_0017850c, mm's Environment_DrawRain, with Environment_GetStormState inlined. MM3D's: no rain at the ranch from
 * the second day once the aliens have been driven off (0x1785EC to 0x178600). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 10 words off: the game tests the storm before the scene (0x1785E4).
static u32 Environment_GetStormState(PlayState* play) {
    u32 stormState = play->unk_882A;

    if ((play->sceneNum == SCENE_OMOYA) && (play->roomNum == 0)) {
        stormState = ((gCommonData.save.day >= 2) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) ? 1 : 0;
    }

    switch (play->sceneNum) {
        case SCENE_13HUBUKINOMITI:
        case SCENE_11GORONNOSATO:
        case SCENE_10YUKIYAMANOMURA:
        case SCENE_14YUKIDAMANOMITI:
        case SCENE_12HAKUGINMAE:
        case SCENE_17SETUGEN:
        case SCENE_GORONRACE:
            if (gCommonData.sceneLayer == 0) {
                stormState = 0;
            }
            break;

        case SCENE_10YUKIYAMANOMURA2:
            if (gCommonData.sceneLayer == 1) {
                stormState = 0;
            }
            break;

        default:
            break;
    }

    if ((play->sceneNum == SCENE_OMOYA) && (gCommonData.save.day >= 2) &&
        CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
        stormState = 0;
    }

    return stormState;
}

void FUN_0017850c(PlayState* play, View* view, struct PlayUnk100* gfxCtx) {
    if (!(GET_ACTIVE_CAM(play)->stateFlags & CAM_STATE_UNDERWATER) && (play->unk_883C == 0)) {
        if (play->unk_883E != 0) {
            if (play->unk_883C == 0) {
                FUN_00183de0(play, view, gfxCtx);
            }
        } else if (!(GET_ACTIVE_CAM(play)->stateFlags & CAM_STATE_UNDERWATER)) {
            if ((Environment_GetStormState(play) != 0) && (play->unk_883C == 0)) {
                FUN_00183de0(play, view, gfxCtx);
            }
        }
    }
}
#endif
}
