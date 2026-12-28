/* armcc 5.04 b82 matched TU. */
/* FUN_001d8698 (0x1D8698): sets the message manager's words at +0x200 and +0x204, the latter the next index of its
 * ring of buffers. FUN_001d86a4 (0x1D86A4): the same for +0x1F8 and +0x1FC, the latter the next index of its ring of
 * words. MessageWindow_SetText calls both. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001d8698(MessageMgr* self, int32_t value) {
    self->unk_200 = value;
    self->unk_204 = value;
}

void FUN_001d86a4(MessageMgr* self, int32_t value) {
    self->unk_1F8 = value;
    self->unk_1FC = value;
}
}
