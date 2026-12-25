/* armcc 5.04 b82 matched TU. */
/* FUN_00116258 (0x116258): ends a game state: takes it off the graphics context, empties the notebook's queue, runs the
 * state's own destroy, and frees its arena and allocations, as mm's GameState_Destroy. Written from the game's code. */
#include "global.h"
#include "tha.h"
#include "gamealloc.h"

// The fields of GameState that this function uses; the type in z3Dplay.h ends before them.
typedef struct Unk116258 {
    /* 0x000 */ char unk_000[0x108];
    /* 0x108 */ void (*destroy)(struct Unk116258* self);
    /* 0x10C */ char unk_10C[0x8];
    /* 0x114 */ TwoHeadArena tha;
    /* 0x124 */ GameAlloc alloc;
} Unk116258;

extern "C" {

void FUN_00116258(Unk116258* self) {
    FUN_00116528(MessageMgr_Get());
    FUN_0013908c()->gameState = NULL;
    FUN_00112998(FUN_001cfcac());
    FUN_001108c4(1);
    if (self->destroy != NULL) {
        self->destroy(self);
    }
    FUN_001393b8(&self->tha);
    GameAlloc_Cleanup(&self->alloc);
    FUN_001162b0(self);
}
}
