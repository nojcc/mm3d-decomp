/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060b688 (0x60B688): the word at +8. Its own unit, so that armcc does not inline it into FUN_0060b680. Written
 * from the game's code. */
#include "sound/stream_file.h"

extern "C" u32 FUN_0060b688(Unk60B688* self) {
    return self->unk_8;
}
