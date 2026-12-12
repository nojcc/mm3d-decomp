/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sram_NES.c.
 * Sram_IncrementDay. eventDayCount is SaveData.totalDay. The day test is `CURRENT_DAY < 4`, mm's `<= 3`.
 * When either week-event flag is set, MM3D stores 0x27B at D_0068D55C before clearing the flags. */
#include "global.h"

extern "C" {

extern s32 D_0068D55C; // 0x0068D55C

void Sram_IncrementDay(void) {
    if (CURRENT_DAY < 4) {
        gCommonData.save.day++;
        gCommonData.save.totalDay++;
    }

    gCommonData.save.bombersCaughtNum = 0;
    gCommonData.save.bombersCaughtOrder[0] = 0;
    gCommonData.save.bombersCaughtOrder[1] = 0;
    gCommonData.save.bombersCaughtOrder[2] = 0;
    gCommonData.save.bombersCaughtOrder[3] = 0;
    gCommonData.save.bombersCaughtOrder[4] = 0;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) || CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) {
        D_0068D55C = 0x27B;
    }
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_73_10);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_85_02);
}
}
