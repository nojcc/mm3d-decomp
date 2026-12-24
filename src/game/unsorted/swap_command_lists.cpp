/* armcc 5.04 b82 matched TU. */
/* Graph_RunBoundCmdlist (0x140B10): runs the bound command list and binds the other one. Written from the game's code.
 */
#include "global.h"

typedef struct Unk140B10 {
    /* 0x00 */ s32 index;
    /* 0x04 */ u32 lists[2];
} Unk140B10;

extern "C" {

void Graph_RunBoundCmdlist(Unk140B10* self) {
    nngxBindCmdlist(self->lists[self->index]);
    nngxRunCmdlist();
    D_006A39EC.unk_4 = self->index;
    self->index = 1 - self->index;
    nngxBindCmdlist(self->lists[self->index]);
    FUN_00132b1c(0x7FFFFFFF);
}
}
