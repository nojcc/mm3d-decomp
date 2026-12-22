/* armcc 5.04 b82 matched TU. */
/* FUN_005c4da4 (0x5C4DA4): sets a place block to its start: no offset, full scale, white. FUN_005c4e14 (0x5C4E14):
 * the same for its caller, which takes the block back. Written from the game's code. */
#include "global.h"

struct Unk5C4DA4 {
    /* 0x00 */ Vec3f a;
    /* 0x0C */ Vec3f b;
    /* 0x18 */ Vec3f c;
    /* 0x24 */ Vec2f d;
    /* 0x2C */ Vec2f e;
    /* 0x34 */ f32 f;
    /* 0x38 */ f32 g[4];
    /* 0x48 */ u32 h;
    /* 0x4C */ u32 i;
}; // size = 0x50

extern "C" {

void FUN_005c4da4(Unk5C4DA4* self) {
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

void* FUN_005c4e14(void* p) {
    Unk5C4DA4* self = (Unk5C4DA4*)p;
    self->a.x = self->a.y = self->a.z = 0.0f;
    self->b.x = self->b.y = self->b.z = 1.0f;
    self->c.x = self->c.y = self->c.z = 0.0f;
    self->d.x = self->d.z = 0.0f;
    self->e.x = self->e.z = 1.0f;
    self->f = 0.0f;
    self->g[0] = self->g[1] = self->g[2] = self->g[3] = 1.0f;
    self->h = 0xFFFFF0F;
    self->i = 0xFFFFF00;
    return self;
}
}
