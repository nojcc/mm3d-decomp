/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_common_data.c.
 * CommonData_Init (0x15C95C), with mm's SaveContext_Init in it. MM3D's: the player's form is human, and it sets the
 * entrance, the time, the item and mask grids and the notebook's alarm,
 * several fields that only MM3D has, and calls FUN_0015e8e8; mm's options are not set. */
#include "global.h"
#include "z3Dsave.h"

extern "C" {

#ifdef NON_MATCHING
// About 41 words off.
void CommonData_Init(void) {
    s32 i;
    s32 row;
    s32 column;

    memset(&gCommonData, 0, sizeof(CommonData));

    gCommonData.seqId = 0xFF;
    gCommonData.ambienceId = 0xFF;
    gCommonData.unk_13758 = 0;
    gCommonData.nextCutsceneIndex = 0xFFEF;
    gCommonData.cutsceneTrigger = 0;
    gCommonData.unk_036A0 = 0xFFFF;
    gCommonData.unk_13760 = 0;
    gCommonData.unk_13762 = 1;
    gCommonData.nextTransitionType = 0xFF;
    gCommonData.unk_13750 = 50;
    gCommonData.entrance = 0x1C00;
    gCommonData.save.playerForm = PLAYER_FORM_HUMAN;
    gCommonData.save.day = 0;
    gCommonData.save.time = CLOCK_TIME_DAWN - 1;
    gCommonData.unk_036A2 = CLOCK_TIME_DAWN - 1;
    gCommonData.unk_03522 = 1;
    gCommonData.unk_03523 = 3;

    for (i = 0; i < 20; i++) {
        row = i / 5;
        column = i % 5;
        gCommonData.save.itemGrid[row][column] = D_00622960[row][column];
    }

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 6; column++) {
            gCommonData.save.maskGrid[row][column] = row * 6 + column;
        }
    }

    gCommonData.save.scheduleAlarm.person = SCHEDULE_ALARM_NONE;
    gCommonData.unk_140CC = 0;
    gCommonData.unk_140D0 = 0;
    gCommonData.unk_140D6 = 0;
    gCommonData.targetHold = 1;
    FUN_0015e8e8();
    gCommonData.unk_140D4 = -1;
}
#endif
}
