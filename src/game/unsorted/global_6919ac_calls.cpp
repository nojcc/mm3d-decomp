/* armcc 5.04 b82 matched TU. */
/* FUN_001f4e0c, FUN_001f4e1c and FUN_0043a8d4 (0x1F4E0C, 0x1F4E1C, 0x43A8D4): call the functions at +0xC, +8 and
 * +4 of D_006919AC with their two arguments. Written from the game's code. */
#include "global.h"

typedef struct Unk6919AC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void (*unk_4)(void* arg0, void* arg1);
    /* 0x8 */ void (*unk_8)(void* arg0, void* arg1);
    /* 0xC */ void (*unk_C)(void* arg0, void* arg1);
} Unk6919AC;

extern "C" {

extern Unk6919AC D_006919AC;

void FUN_001f4e0c(void* arg0, void* arg1) {
    D_006919AC.unk_C(arg0, arg1);
}

void FUN_001f4e1c(void* arg0, void* arg1) {
    D_006919AC.unk_8(arg0, arg1);
}

void FUN_0043a8d4(void* arg0, void* arg1) {
    D_006919AC.unk_4(arg0, arg1);
}
}
