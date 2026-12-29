/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * Environment_LerpFogColor, in its own unit so Environment_LerpRGB8 stays inlined into the matched
 * ambient and diffuse lerps. The candidate named this Environment_LerpAmbientColor; that function is
 * already matched, and these bytes are the fog color. */
#include "global.h"

extern "C" {

void Environment_LerpFogColor(PlayState* play, Color_RGB8* to, f32 lerp) {
    Environment_LerpRGB8(play->fogColor, to, lerp, play->adjFogColor);
}
}
