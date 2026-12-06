/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_env_flags.c.
 * Function bodies unchanged. */
#include "global.h"

extern "C" {

void CutsceneFlags_UnsetAll(PlayState* play) {
    u8 i;

    for (i = 0; i < ARRAY_COUNT(play->cutsceneFlags); i++) {
        play->cutsceneFlags[i] = 0;
    }
}
}
