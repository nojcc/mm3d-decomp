/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d41d0 (0x5D41D0): the handle that points at a sound lets go of it (include/z3Docarina.h). FUN_005d0fc0 calls
 * it before another handle takes the sound. Written from the game's code. */
#include "z3Docarina.h"
#include "sound/player.h"

extern "C" void FUN_005d41d0(Unk193F34* self) {
    self->unk_08.handle->FUN_00155014();
}
