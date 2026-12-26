/* RVCT 4.1 b1049 matched TU. */
/* A reader of a stream file. FUN_0060d2a4 (0x60D2A4) gives the word that FUN_0060b688 reads, or 0 without a file;
 * FUN_0060d2b8 (0x60D2B8) whether there is a file and its byte at +4 is zero. Written from the game's code. */
#include "sound/stream_file.h"

extern "C" {

u32 FUN_0060d2a4(Unk60D2B8* self) {
    if (self->unk_0 == NULL) {
        return 0;
    }
    return FUN_0060b680(self->unk_0);
}

bool FUN_0060d2b8(Unk60D2B8* self) {
    if (self->unk_0 == NULL) {
        return false;
    }
    return self->unk_0->unk_4 == 0;
}
}
