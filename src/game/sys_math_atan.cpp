/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/sys_math_atan.c.
 * Math_Atan2S's body is unchanged. Math_GetAtan2Tbl is static here: MM3D inlines it into Math_Atan2S
 * and has no copy of its own. sATan2Tbl is the game's (include/variables.h). MM3D's Math_Atan2S_XY
 * (0x1BEEE0) swaps its arguments and runs on into Math_Atan2S, which C cannot express. */
#include "global.h"

extern "C" {

static u16 Math_GetAtan2Tbl(f32 y, f32 x) {
    return sATan2Tbl[(s32)((y / x) * 0x400)];
}

s16 Math_Atan2S(f32 y, f32 x) {
    s32 angle;

    if (y == 0.0f) {
        if (x >= 0.0f) {
            angle = 0;
        } else {
            angle = 0x8000;
        }
    } else if (x == 0.0f) {
        if (y >= 0.0f) {
            angle = 0x4000;
        } else {
            angle = 0xC000;
        }
    } else if (y >= 0.0f) {
        if (x >= 0.0f) {
            if (y <= x) {
                angle = Math_GetAtan2Tbl(y, x);
            } else {
                angle = 0x4000 - Math_GetAtan2Tbl(x, y);
            }
        } else {
            if (-x < y) {
                angle = Math_GetAtan2Tbl(-x, y) + 0x4000;
            } else {
                angle = 0x8000 - Math_GetAtan2Tbl(y, -x);
            }
        }
    } else if (x < 0.0f) {
        if (-y <= -x) {
            angle = Math_GetAtan2Tbl(-y, -x) + 0x8000;
        } else {
            angle = 0xC000 - Math_GetAtan2Tbl(-x, -y);
        }
    } else {
        if (x < -y) {
            angle = Math_GetAtan2Tbl(x, -y) + 0xC000;
        } else {
            angle = -Math_GetAtan2Tbl(-y, x);
        }
    }
    return angle;
}

#ifdef NON_MATCHING
static f32 Math_Atan2F(f32 y, f32 x) {
    return BINANG_TO_RAD(Math_Atan2S(y, x));
}

// 3 words off: the game swaps x and y through s2 starting from x (s2 = s0), this from y.
// Match the OoT implementation of Math_Atan2F
f32 Math_Atan2F_XY(f32 x, f32 y) {
    return Math_Atan2F(y, x);
}
#endif
}
