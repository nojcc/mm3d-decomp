/* armcc 5.04 b82 matched TU. */
/* FUN_0031a1d8 (0x31A1D8): whether Gyorg is in the cutscene FUN_00276bfc; MM3D's, with no mm version. Written from
 * the game's code. */
#include "game/actors/Boss_03/z_boss_03.h"

extern "C" {

bool FUN_0031a1d8(Boss03* self) {
    return self->actionFunc == FUN_00276bfc;
}
}
