/* armcc 5.04 b82 matched TU. */
/* FUN_00500404 (0x500404): calls FUN_00237624 with its arguments, then plays sound 0x10001EF. FUN_0050d4b4
 * (0x50D4B4): spawns shield particles with its arguments, then plays sound 0x10001EF. FUN_0050f718 (0x50F718): calls
 * FUN_00237958 with its arguments, then plays sound 0x10001EF. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00237624(PlayState* play, Vec3f* pos); // 0x237624

void FUN_00500404(PlayState* play, Vec3f* pos) {
    FUN_00237624(play, pos);
    Audio_PlaySfx(0x10001EF);
}

void FUN_0050d4b4(PlayState* play, Vec3f* pos, s32 arg2) {
    CollisionCheck_SpawnShieldParticles(play, pos, arg2);
    Audio_PlaySfx(0x10001EF);
}

void FUN_00237958(PlayState* play, Vec3f* pos); // 0x237958

void FUN_0050f718(PlayState* play, Vec3f* pos) {
    FUN_00237958(play, pos);
    Audio_PlaySfx(0x10001EF);
}
}
