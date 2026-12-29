/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sub_s.c.
 * SubS_GetDayDependentPath is NON_MATCHING: see the comment on it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 42 words off: the game saves one more register, and the registers of play and of the path differ (0x2BFDB4).
static s16 sPathDayFlags[] = { 0x40, 0x20, 0x10, 8, 4, 2, 1, -1 };

Path* SubS_GetDayDependentPath(PlayState* play, u8 pathIndex, u8 pathIndexNone, s32* startPointIndex) {
    Path* path = NULL;
    s32 found = false;
    s16 time1 = TRUNCF_BINANG(TIME_TO_MINUTES_F(CURRENT_TIME));
    s16 time2 = TRUNCF_BINANG(TIME_TO_MINUTES_F(CURRENT_TIME));
    s32 time = ((time1 % 60) + (time2 / 60) * 60) / 30;
    s32 day = CURRENT_DAY;

    if (pathIndex == pathIndexNone) {
        return NULL;
    }

    while (pathIndex != ADDITIONAL_PATH_INDEX_NONE) {
        path = &play->setupPathList[pathIndex];
        if (path->customValue & sPathDayFlags[day]) {
            found = true;
            break;
        }
        pathIndex = path->additionalPathIndex;
    }

    if (found == true) {
        *startPointIndex = time;
        *startPointIndex = CLAMP(*startPointIndex, 0, path->count - 1);
    } else {
        *startPointIndex = 0;
    }

    return path;
}
#endif
}
