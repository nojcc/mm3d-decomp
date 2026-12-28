/* armcc 5.04 b82 matched TU. */
/* FUN_004192f4 (0x4192F4) and FUN_00419310 (0x419310): call FUN_003c1e7c on the list at +0x14 with 0 when it has an
 * entry, and with 1 when it has two. FUN_00493e88 (0x493E88) and FUN_00493ee8 (0x493EE8) make the same two calls,
 * after stopping the first or the second of the list's animation players (speed 0.0f, loop 0) when it has its +0x4
 * word set. Written from the game's code. */
#include "global.h"
#include "unk_3c1e7c.h"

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

void FUN_00493e88(void* owner, Unk4192F4* obj) {
    Unk3C1E7C* list = &obj->unk_14;

    if (list->unk_C != 0) {
        if (list->unk_4 != NULL) {
            list->unk_10[0].SetSpeed(0.0f);
            list->unk_10[0].SetLoop(0);
        }
        FUN_003c1e7c(list, 0);
    }
}

void FUN_00493ee8(void* owner, Unk4192F4* obj) {
    Unk3C1E7C* list = &obj->unk_14;

    if (list->unk_C >= 2) {
        if (list->unk_4 != NULL) {
            list->unk_10[1].SetSpeed(0.0f);
            list->unk_10[1].SetLoop(0);
        }
        FUN_003c1e7c(list, 1);
    }
}
}
