/* armcc 5.04 b82 matched TU. */
/* FUN_001361b4 (0x1361B4): FUN_001361bc on the pointer at +0x1F8. FUN_00146328 (0x146328): FUN_00146330 on the one
 * at +0x1FC. Each goes on to the next function; 0x1320C4 calls both on one object. Written from the game's code. */
#include "global.h"

struct Unk1361BC;
struct Unk146330;

struct Unk1361B4 {
    /* 0x000 */ char unk_000[0x1F8];
    /* 0x1F8 */ Unk1361BC* unk_1F8;
    /* 0x1FC */ Unk146330* unk_1FC;
};

extern "C" {

void* FUN_001361bc(Unk1361BC* self); // 0x1361BC
void* FUN_00146330(Unk146330* self); // 0x146330

void* FUN_001361b4(Unk1361B4* self) {
    return FUN_001361bc(self->unk_1F8);
}

void* FUN_00146328(Unk1361B4* self) {
    return FUN_00146330(self->unk_1FC);
}
}
