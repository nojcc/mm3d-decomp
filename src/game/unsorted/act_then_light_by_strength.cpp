/* armcc 5.04 b82 matched TU. */
/* FUN_0050c7d8 (0x50C7D8): runs the actor's action and gives its light a color and a radius by its strength. Written
 * from the game's code. */
#include "global.h"

struct Unk50C7D8;
typedef void (*Unk50C7D8Func)(Unk50C7D8* self, PlayState* play);

struct Unk50C7D8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ LightInfo lightInfo;
    /* 0x26C */ f32 strength;
    /* 0x270 */ char unk_270[0x10];
    /* 0x280 */ Unk50C7D8Func actionFunc;
}; // size = 0x284

extern "C" {

void FUN_0050c7d8(Unk50C7D8* self, PlayState* play) {
    self->actionFunc(self, play);
    Lights_PointNoGlowSetInfo(&self->lightInfo, self->actor.world.pos.x, self->actor.world.pos.y,
                              self->actor.world.pos.z, (u8)(self->strength * 255.0f), (u8)(self->strength * 255.0f),
                              (u8)(self->strength * 100.0f), self->strength * 800.0f, 8);
}
}
