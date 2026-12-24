/* armcc 5.04 b82 matched TU. */
/* FUN_00155188 (0x155188): clears a voice's settings. Written from the game's code. */
#include "global.h"

struct Unk155188 {
    u8 a, b, c, d, e;
    u8 h[2];
    u8 f, g, i, j;
    u8 k[2];
};

extern "C" {

Unk155188* FUN_00155188(Unk155188* self) {
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    self->e = 127;
    self->f = 64;
    self->g = 0;
    self->i = 0;
    self->j = 0;
    memset(self->k, -1, 2);
    *(u16*)self->h = 0;
    return self;
}
}
