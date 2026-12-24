/* armcc 5.04 b82 matched TU. */
/* FUN_001112bc (0x1112BC): empties the lists of the singleton at 0x727598, which Graph_DrawFrame (0x106750) passes it,
 * and clears its count. Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639da0.h"

extern "C" {

void FUN_001112bc(Unk639DA0* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        FUN_001332c0(&self->lists[i]);
    }
    FUN_001332c0(self->unk_08);
    self->count = 0;
}
}
