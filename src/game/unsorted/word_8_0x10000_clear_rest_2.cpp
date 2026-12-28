/* armcc 5.04 b82 matched TU. */
/* FUN_001328cc (0x1328CC): sets the word at +8 to 0x10000 and clears the rest. Written from the game's code. */
#include "global.h"
#include "unk_1996cc.h"

extern "C" {

void FUN_001328cc(Unk1996CCBuffer* self) {
    self->size = 0;
    self->location = 0x10000;
    self->data = 0;
    self->unk_14 = 0;
    self->twice = 0;
    self->which = 0;
    self->ids[1] = 0;
    self->ids[0] = 0;
    self->addr[1] = 0;
    self->addr[0] = 0;
}
}
