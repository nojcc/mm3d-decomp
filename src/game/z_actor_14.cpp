/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c: func_800B715C, kept as FUN_004e04f4 (its symbols/functions.csv name). Body unchanged. */
#include "global.h"

extern "C" s32 FUN_004e04f4(PlayState* play) {
    return GET_PLAYER(play)->stateFlags2 & PLAYER_STATE2_8;
}
