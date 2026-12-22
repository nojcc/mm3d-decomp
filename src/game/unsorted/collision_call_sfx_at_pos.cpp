/* armcc 5.04 b82 matched TU. */
/* FUN_00516e78 (0x516E78): calls FUN_00237958 with its first two arguments and 8, then plays sound 0x10001EF at its
 * third. FUN_00516e9c (0x516E9C): calls FUN_00237958 with its first two arguments and 8, then plays sound 0x100024E
 * at its third. FUN_005171ec (0x5171EC): calls FUN_00237624 with its first two arguments and 8, then plays sound
 * 0x100024E at its third. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00237958(PlayState* play, Vec3f* v, s32 arg); // 0x237958

void FUN_00516e78(PlayState* play, Vec3f* v, Vec3f* pos) {
    FUN_00237958(play, v, 8);
    Audio_PlaySfx_AtPos(pos, 0x10001EF);
}

void FUN_00237958(PlayState* play, Vec3f* v, s32 arg); // 0x237958

void FUN_00516e9c(PlayState* play, Vec3f* v, Vec3f* pos) {
    FUN_00237958(play, v, 8);
    Audio_PlaySfx_AtPos(pos, 0x100024E);
}

void FUN_00237624(PlayState* play, Vec3f* v, s32 arg); // 0x237624

void FUN_005171ec(PlayState* play, Vec3f* v, Vec3f* pos) {
    FUN_00237624(play, v, 8);
    Audio_PlaySfx_AtPos(pos, 0x100024E);
}
}
