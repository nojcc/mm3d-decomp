/* armcc 5.04 b82 matched TU. */
/* FUN_00329004 (0x329004): calls FUN_00370a8c on the skeleton at +0x250, then frees it. Written from the game's code.
 */
#include "global.h"

typedef struct Unk329004 {
    /* 0x0 */ char unk_0[0x250];
    /* 0x250 */ SkelAnime skelAnime;
} Unk329004;

extern "C" {

void FUN_00370a8c(SkelAnime* skelAnime); // 0x370A8C

void FUN_00329004(Unk329004* self) {
    FUN_00370a8c(&self->skelAnime);
    FUN_001fd148(&self->skelAnime);
}
}
