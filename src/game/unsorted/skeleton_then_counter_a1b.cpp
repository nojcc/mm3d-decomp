/* armcc 5.04 b82 matched TU. */
/* FUN_00403548 (0x403548): runs FUN_001fd148 on the skeleton, then lowers the byte at +0xA1B of the object at +0xD1D4
 * of the play state by 1. Written from the game's code. */
#include "global.h"

typedef struct Unk403548Obj {
    /* 0x000 */ char unk_000[0xA1B];
    /* 0xA1B */ u8 unk_A1B;
} Unk403548Obj;

typedef struct Unk403548Play {
    /* 0x0 */ char unk_0[0xD1D4];
    /* 0xD1D4 */ Unk403548Obj* unk_D1D4;
} Unk403548Play;

typedef struct Unk403548 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk403548;

extern "C" {

void FUN_00403548(Unk403548* self, Unk403548Play* play) {
    FUN_001fd148(&self->skelAnime);
    play->unk_D1D4->unk_A1B--;
}
}
