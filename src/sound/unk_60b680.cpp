/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060b680 (0x60B680): FUN_0060b688 (0x60B688, unk_60b688.cpp), the function after it, on the object at +0x68;
 * armlink's --branchnop made the tail call a NOP. Written from the game's code. */
#include "sound/stream_file.h"

extern "C" u32 FUN_0060b680(Unk60D2B8Sub* self) {
    return FUN_0060b688(self->unk_68);
}
