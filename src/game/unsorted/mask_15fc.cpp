/* armcc 5.04 b82 matched TU. */
/* FUN_004de2d8 (0x4DE2D8): the collision context's flags masked with its second argument. Written from the game's
 * code. */
#include "global.h"

extern "C" {

u32 FUN_004de2d8(CollisionContext* colCtx, u32 mask) {
    return colCtx->flags & mask;
}
}
