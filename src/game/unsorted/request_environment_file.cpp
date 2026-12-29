/* armcc 5.04 b82 matched TU. */
/* FUN_0014efe4 (0x14EFE4): asks for the environment's file; FUN_00160a90 takes it with the play state. Its last two
 * arguments are not read, but FUN_00138420 passes them (0x138448, 0x138454). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

extern "C" {

void FUN_0014efe4(Unk157D20* loader, PlayState* play, void* envCtx, s32 arg3) {
    FUN_00167bf0(loader, "rom:/kankyo/common.gar.lzs", 0x5F000000, FUN_00160a90, play);
}
}
