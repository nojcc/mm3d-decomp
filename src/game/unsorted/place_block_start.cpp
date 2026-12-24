/* armcc 5.04 b82 matched TU. */
/* FUN_005c4da4 (0x5C4DA4): sets a place block to its start: no offset, full scale, white. FUN_005c4e14 (0x5C4E14):
 * the block's constructor, which does the same. Written from the game's code. */
#include "grezzo/class_0063c740.h"

extern "C" {

void FUN_005c4da4(Unk5C4E14* self) {
    self->a.x = self->a.y = self->a.z = 0.0f;
    self->b.x = self->b.y = self->b.z = 1.0f;
    self->c.x = self->c.y = self->c.z = 0.0f;
    self->d.x = self->d.z = 0.0f;
    self->e.x = self->e.z = 1.0f;
    self->f = 0.0f;
    self->g[0] = self->g[1] = self->g[2] = self->g[3] = 1.0f;
    self->h = 0xFFFFF0F;
    self->i = 0xFFFFF00;
}
}

Unk5C4E14::Unk5C4E14() {
    a.x = a.y = a.z = 0.0f;
    b.x = b.y = b.z = 1.0f;
    c.x = c.y = c.z = 0.0f;
    d.x = d.z = 0.0f;
    e.x = e.z = 1.0f;
    f = 0.0f;
    g[0] = g[1] = g[2] = g[3] = 1.0f;
    h = 0xFFFFF0F;
    i = 0xFFFFF00;
}
