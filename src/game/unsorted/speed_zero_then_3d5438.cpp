/* armcc 5.04 b82 matched TU. */
/* FUN_004a50b4 (0x4A50B4): clears the speed and sets the function at +0x348 to 0x3D5438. Written from the game's code.
 */
#include "global.h"

typedef void (*Unk4A50B4Func)(struct Unk4A50B4*, PlayState*);

typedef struct Unk4A50B4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x150];
    /* 0x348 */ Unk4A50B4Func actionFunc;
} Unk4A50B4;

extern "C" {

void FUN_004a50b4(Unk4A50B4* self) {
    self->actor.speed = 0.0f;
    self->actionFunc = FUN_003d5438;
}
}
