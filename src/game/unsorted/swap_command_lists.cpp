/* armcc 5.04 b82 matched TU. */
/* Graph_RunBoundCmdlist (0x140B10): runs the bound command list and binds the other one. Written from the game's code.
 */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

extern "C" {

void Graph_RunBoundCmdlist(Unk131970* self) {
    nngxBindCmdlist(self->lists[self->current]);
    nngxRunCmdlist();
    D_006A39EC.unk_4 = self->current;
    self->current = 1 - self->current;
    nngxBindCmdlist(self->lists[self->current]);
    FUN_00132b1c(0x7FFFFFFF);
}
}
