/* armcc 5.04 b82 matched TU. */
/* FUN_0021fda4 (0x21FDA4): sets the halfword at +0x864C of the play state when it changes, marks it and clears the
 * float at +0x8650. Written from the game's code. */
#include "global.h"

typedef struct Unk21FDA4Interface {
    /* 0x000 */ char unk_000[0x220];
    /* 0x220 */ u16 unk_220;
    /* 0x222 */ char unk_222[0x2];
    /* 0x224 */ u16 unk_224;
    /* 0x226 */ char unk_226[0x2];
    /* 0x228 */ f32 unk_228;
} Unk21FDA4Interface;

typedef struct Unk21FDA4 {
    /* 0x0000 */ char unk_0000[0x8428];
    /* 0x8428 */ Unk21FDA4Interface unk_8428;
} Unk21FDA4;

extern "C" {

void FUN_0021fda4(Unk21FDA4* play, u16 value) {
    Unk21FDA4Interface* interfaceCtx = &play->unk_8428;

    if (interfaceCtx->unk_224 != value) {
        interfaceCtx->unk_224 = value;
        interfaceCtx->unk_220 = 1;
        interfaceCtx->unk_228 = 0.0f;
    }
}
}
