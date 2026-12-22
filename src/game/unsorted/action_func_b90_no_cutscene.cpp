/* armcc 5.04 b82 matched TU. */
/* FUN_0033fc88 (0x33FC88): sets the actor's action function at +0xB90 to FUN_0034382c once no cutscene runs.
 * FUN_00343d20 (0x343D20): sets the actor's action function at +0xB90 to FUN_00343d3c once no cutscene runs. Written
 * from the game's code. */
#include "global.h"

struct Unk33FC88;
typedef void (*Unk33FC88ActionFunc)(struct Unk33FC88*, PlayState*);

typedef struct Unk33FC88 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x998];
    /* 0xB90 */ Unk33FC88ActionFunc actionFunc;
} Unk33FC88;

extern "C" {

void FUN_0034382c(Unk33FC88* self, PlayState* play); // 0x34382C, not read yet

void FUN_0033fc88(Unk33FC88* self, PlayState* play) {
    if (play->csCtx.state == 0) {
        self->actionFunc = FUN_0034382c;
    }
}

void FUN_00343d3c(Unk33FC88* self, PlayState* play); // 0x343D3C, not read yet

void FUN_00343d20(Unk33FC88* self, PlayState* play) {
    if (play->csCtx.state == 0) {
        self->actionFunc = FUN_00343d3c;
    }
}
}
