/* armcc 5.04 b82 matched TU. */
/* FUN_00403ee0 (0x403EE0): runs FUN_001fd148 on the skeleton at +0x3EC, then hands the model at +0x6E8 to FUN_001ee4b4.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk403EE0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1F4];
    /* 0x3EC */ SkelAnime skelAnime;
    /* 0x478 */ char unk_478[0x270];
    /* 0x6E8 */ void* model;
} Unk403EE0;

extern "C" {

struct Unk1097F4* FUN_001f19e8(void);      // 0x1F19E8
void FUN_001ee4b4(void* mgr, void* model); // 0x1EE4B4

void FUN_00403ee0(Unk403EE0* self) {
    FUN_001fd148(&self->skelAnime);
    FUN_001ee4b4(FUN_001f19e8(), self->model);
}
}
