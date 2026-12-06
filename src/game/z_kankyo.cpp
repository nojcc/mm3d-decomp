/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * Function bodies unchanged except that CURRENT_TIME and the timeSpeedOffset read drop mm's `(void)0,`. */
#include "global.h"

extern "C" {

f32 Environment_LerpWeight(u16 max, u16 min, u16 val) {
    f32 diff = max - min;

    if (diff != 0.0f) {
        f32 ret = 1.0f - (max - val) / diff;

        if (!(ret >= 1.0f)) {
            return ret;
        }
    }

    return 1.0f;
}

u16 Environment_GetTimeSpeed(PlayState* play) {
    u16 timeSpeed = 0;

    if (R_TIME_SPEED != 0) {
        timeSpeed = R_TIME_SPEED + (u16)gCommonData.save.timeSpeedOffset;
    }

    return timeSpeed;
}

u8 Environment_IsFinalHours(PlayState* play) {
    u8 ret = false;

    if ((gCommonData.save.day == 3) && (gCommonData.save.time < CLOCK_TIME(6, 0))) {
        ret = true;
    }

    return ret;
}
}
