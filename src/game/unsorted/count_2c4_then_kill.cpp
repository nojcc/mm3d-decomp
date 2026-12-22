/* armcc 5.04 b82 matched TU. */
/* FUN_00540f60 (0x540F60): counts the byte at +0x2C4 up and kills the actor once it reaches the word at 0x671C3C.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk540F60 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCC];
    /* 0x2C4 */ u8 timer;
} Unk540F60;

extern "C" {

extern s32 D_00671C3C;

void FUN_00540f60(Unk540F60* self) {
    self->timer++;
    if (self->timer >= D_00671C3C) {
        Actor_Kill(&self->actor);
    }
}
}
