/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sram_NES.c.
 * SaveFile_Load, mm's Sram_OpenSave. MM3D's:
 *   - it takes the save writer and reads the file with a request (0x346A98 to 0x346AF8);
 *   - a statue's save (0x346B20) starts at the statue (0x346B38), where mm looks at the owl's;
 *   - the first cycle also sets unk_036A2 (0x346C84), and there is no scarecrow's song;
 *   - it ends with two calls that take the entrance (0x346BA8 to 0x346BC0). */
#include "global.h"
#include "grezzo/class_00639d78.h"

extern "C" {

#ifdef NON_MATCHING
// About 170 words off.
void SaveFile_Load(SaveWriter* writer) {
    Unk63A094* request;
    s32 i;

    memset(writer->buffer, 0, SAVE_FILE_SIZE);
    request = FUN_0012b24c(D_006A09A4[gCommonData.fileNum], writer->buffer, SAVE_FILE_SIZE);
    request->SetUnk1B(1);
    FUN_001f1990(&D_006F8180, request);
    FUN_00160e94(request);

    if (!SdkResult_IsFailure(request->GetResult())) {
        FUN_00177c74(&gCommonData, writer->buffer, SAVE_FILE_SIZE);
    }

    Sdk_PanicIfFailed(request->GetResult());
    FUN_001de154(request);

    gCommonData.save.magicLevel = 0;

    if (!gCommonData.statueSave) {
        for (i = 0; i < ARRAY_COUNT(gCommonData.save.eventInf); i++) {
            gCommonData.save.eventInf[i] = 0;
        }

        for (i = 0; i < ARRAY_COUNT(gCommonData.cycleSceneFlags); i++) {
            gCommonData.cycleSceneFlags[i].chest = gCommonData.save.permanentSceneFlags[i].chest;
            gCommonData.cycleSceneFlags[i].switch0 = gCommonData.save.permanentSceneFlags[i].switch0;
            gCommonData.cycleSceneFlags[i].switch1 = gCommonData.save.permanentSceneFlags[i].switch1;
            gCommonData.cycleSceneFlags[i].clearedRoom = gCommonData.save.permanentSceneFlags[i].clearedRoom;
            gCommonData.cycleSceneFlags[i].collectible = gCommonData.save.permanentSceneFlags[i].collectible;
        }

        for (i = 0; i < TIMER_ID_MAX; i++) {
            gCommonData.timerStates[i] = TIMER_STATE_OFF;
            gCommonData.timerCurTimes[i] = SECONDS_TO_TIMER(0);
            gCommonData.timerTimeLimits[i] = SECONDS_TO_TIMER(0);
            gCommonData.timerStartOsTimes[i] = 0;
            gCommonData.timerStopTimes[i] = SECONDS_TO_TIMER(0);
            gCommonData.timerPausedOsTimes[i] = 0;
        }

        if (gCommonData.save.isFirstCycle) {
            gCommonData.entrance = ENTRANCE(SOUTH_CLOCK_TOWN, 0);
            gCommonData.save.day = 0;
            gCommonData.save.time = CLOCK_TIME(6, 0) - 1;
            gCommonData.unk_036A2 = CLOCK_TIME(6, 0) - 1;
        } else {
            gCommonData.entrance = ENTRANCE(CUTSCENE, 0);
            gCommonData.nextCutsceneIndex = 0;
            gCommonData.save.playerForm = PLAYER_FORM_HUMAN;
        }
    } else {
        gCommonData.entrance = gCommonData.statueEntrance;

        if ((gCommonData.entrance == ENTRANCE(SOUTHERN_SWAMP_POISONED, 10)) &&
            CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            gCommonData.entrance = ENTRANCE(SOUTHERN_SWAMP_CLEARED, 10);
        } else if ((gCommonData.entrance == ENTRANCE(MOUNTAIN_VILLAGE_WINTER, 8)) &&
                   CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE)) {
            gCommonData.entrance = ENTRANCE(MOUNTAIN_VILLAGE_SPRING, 8);
        }

        for (i = 0; i < ARRAY_COUNT(gCommonData.cycleSceneFlags); i++) {
            gCommonData.cycleSceneFlags[i].chest = gCommonData.save.permanentSceneFlags[i].chest;
            gCommonData.cycleSceneFlags[i].switch0 = gCommonData.save.permanentSceneFlags[i].switch0;
            gCommonData.cycleSceneFlags[i].switch1 = gCommonData.save.permanentSceneFlags[i].switch1;
            gCommonData.cycleSceneFlags[i].clearedRoom = gCommonData.save.permanentSceneFlags[i].clearedRoom;
            gCommonData.cycleSceneFlags[i].collectible = gCommonData.save.permanentSceneFlags[i].collectible;
        }
    }

    FUN_00221fe0(gCommonData.entrance);
    FUN_00231ba0(gCommonData.entrance);
}
#endif
}
