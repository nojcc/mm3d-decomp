/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_sub_s.c: SubS_InCsMode (0x317C14), far from the rest of z_sub_s.c in the game. Body unchanged. */
#include "global.h"

extern "C" s32 SubS_InCsMode(PlayState* play) {
    s32 inCsMode = false;

    if (Play_InCsMode(play)) {
        inCsMode = true;
    }

    return inCsMode;
}
