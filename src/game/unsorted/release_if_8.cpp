/* FUN_001218f0 (0x1218F0): when the word at +8 of an object (no header; SfxPlayMgr's destructor passes its member at
 * +0x6BC) is set, hands the object to FUN_0013c774. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk1218F0 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ void* unk_8;
} Unk1218F0;

extern "C" void FUN_0013c774(void* self);

extern "C" void FUN_001218f0(Unk1218F0* self) {
    if (self->unk_8 != NULL) {
        FUN_0013c774(self);
    }
}
