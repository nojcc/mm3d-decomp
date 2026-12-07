/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * Function bodies unchanged except that CURRENT_TIME and the timeSpeedOffset read drop mm's `(void)0,`, and that the
 * light colors are PlayState's own fields where mm reads play->envCtx; Environment_LerpRGB8 is static because MM3D
 * inlines it. MM3D's Environment_LerpAmbientColor also lerps PlayState's unk_8803, a color of its own, into
 * unk_87C6. */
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

    if ((gCommonData.save.day == 3) && (CURRENT_TIME < CLOCK_TIME(6, 0))) {
        ret = true;
    }

    return ret;
}

static void Environment_LerpRGB8(u8* from, Color_RGB8* to, f32 lerp, s16* dst) {
    Color_RGB8 result;

    Color_RGB8_Lerp((Color_RGB8*)from, to, lerp, &result);

    dst[0] = result.r - from[0];
    dst[1] = result.g - from[1];
    dst[2] = result.b - from[2];
}

void Environment_LerpAmbientColor(PlayState* play, Color_RGB8* to, f32 lerp) {
    Environment_LerpRGB8(play->ambientColor, to, lerp, play->adjAmbientColor);
    Environment_LerpRGB8(play->unk_8803, to, lerp, play->unk_87C6);
}

void Environment_LerpDiffuseColor(PlayState* play, Color_RGB8* to, f32 lerp) {
    Environment_LerpRGB8(play->light1Color, to, lerp, play->adjLight1Color);
    Environment_LerpRGB8(play->light2Color, to, lerp, play->adjLight2Color);
}
}
