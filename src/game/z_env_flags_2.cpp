/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_env_flags.c.
 * CutsceneFlags_Get, in its own unit so CutsceneFlags_UnsetAll stays as it is.
 * UnsetAll clears the flags as words; this getter reads them as halfwords. */
#include "global.h"

extern "C" {

s32 CutsceneFlags_Get(PlayState* play, s16 flag) {
    s16 index = flag / 16;
    s16 bit = flag % 16;
    s16 mask = 1 << bit;

    return ((u16*)play->cutsceneFlags)[index] & mask;
}
}
