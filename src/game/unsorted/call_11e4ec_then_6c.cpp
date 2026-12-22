/* armcc 5.04 b82 matched TU. */
/* FUN_001101f4 (0x1101F4): calls FUN_0011e4ec with its arguments, then the function at +0x6C of its second argument,
 * when it is set, with it and the word at +0x70. Written from the game's code. */
#include "global.h"

typedef struct Unk1101F4 Unk1101F4;

struct Unk1101F4 {
    /* 0x00 */ char unk_00[0x6C];
    /* 0x6C */ void (*unk_6C)(Unk1101F4* self, void* arg);
    /* 0x70 */ void* unk_70;
};

extern "C" {

void FUN_0011e4ec(void* a, Unk1101F4* obj); // 0x11E4EC

void FUN_001101f4(void* a, Unk1101F4* obj) {
    FUN_0011e4ec(a, obj);
    if (obj->unk_6C != NULL) {
        obj->unk_6C(obj, obj->unk_70);
    }
}
}
