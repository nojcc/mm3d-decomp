/* armcc 5.04 b82 matched TU. */
/* FUN_00191858 (0x191858): frees the two buffers of FUN_00161234's object, keeps its argument, and clears unk_1E
 * when that is not 0. Written from the game's code. */
#include "grezzo/class_0063a230.h"

extern "C" {
void FUN_00191858(Unk63A230* self, u8 mode) {
    self->FreeBuffers();
    self->unk_1C = mode;
    if (mode != 0) {
        self->unk_1E = 0;
    }
}
}
