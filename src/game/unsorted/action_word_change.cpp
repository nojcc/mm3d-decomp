/* armcc 5.04 b82 matched TU. */
/* FUN_0021fda4 (0x21FDA4): sets the halfword at +0x864C of the play state when it changes, marks it and clears the
 * float at +0x8650. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0021fda4(PlayState* play, u16 value) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    if (interfaceCtx->unk_224 != value) {
        interfaceCtx->unk_224 = value;
        interfaceCtx->unk_220 = 1;
        interfaceCtx->unk_228 = 0.0f;
    }
}
}
