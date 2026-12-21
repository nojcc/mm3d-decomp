/* armcc 5.04 b82 matched TU. */
/* FUN_0041245c: draws a model at a matrix: sets its matrix (FUN_001fe898), then draws it (FUN_0020a898), as En_Vase's
 * draw does inline; its first argument (the play state at the callers 0x3FBFC8 and 0x41C39C) is not read. Written from
 * the game's code; no assert string names the file. */
#include "global.h"

extern "C" void FUN_0041245c(PlayState* play, void* model, MtxF* mtx) {
    FUN_001fe898(model, mtx);
    FUN_0020a898(model, 0);
}
