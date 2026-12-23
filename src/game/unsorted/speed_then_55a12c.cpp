/* armcc 5.04 b82 matched TU. */
/* FUN_002fdac8 (0x2FDAC8): sets the speed to 2.5f and the function at +0x698 to 0x55A12C. Written from the game's code.
 */
#include "global.h"

typedef void (*Unk2FDAC8Func)(struct Unk2FDAC8*, PlayState*);

typedef struct Unk2FDAC8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4A0];
    /* 0x698 */ Unk2FDAC8Func actionFunc;
} Unk2FDAC8;

extern "C" {

void FUN_002fdac8(Unk2FDAC8* self) {
    self->actor.speed = 2.5f;
    self->actionFunc = FUN_0055a12c;
}
}
