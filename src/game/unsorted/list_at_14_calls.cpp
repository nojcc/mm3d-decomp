/* armcc 5.04 b82 matched TU. */
/* FUN_004192f4 (0x4192F4) and FUN_00419310 (0x419310): call FUN_003c1e7c on the list at +0x14 with 0 when it has an
 * entry, and with 1 when it has two. Written from the game's code. */
#include "global.h"

typedef struct Unk3C1E7C {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u16 unk_C; // the count
} Unk3C1E7C;

typedef struct Unk4192F4 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk3C1E7C unk_14;
} Unk4192F4;

extern "C" {

void FUN_004192f4(void* arg0, Unk4192F4* obj) {
    Unk3C1E7C* list = &obj->unk_14;

    if (list->unk_C != 0) {
        FUN_003c1e7c(list, 0);
    }
}

void FUN_00419310(void* arg0, Unk4192F4* obj) {
    Unk3C1E7C* list = &obj->unk_14;

    if (list->unk_C >= 2) {
        FUN_003c1e7c(list, 1);
    }
}
}
