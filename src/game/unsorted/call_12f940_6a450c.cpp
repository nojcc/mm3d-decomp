/* armcc 5.04 b82 matched TU. */
/* FUN_00123760 (0x123760): hands the word at +4 of D_006A450C to FUN_0012f940. Written from the game's code. */
#include "global.h"

typedef struct Unk123760Global {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4;
} Unk123760Global;

extern "C" {

extern Unk123760Global D_006A450C;
void FUN_0012f940(void* value); // 0x12F940

void FUN_00123760(void) {
    FUN_0012f940(D_006A450C.unk_4);
}
}
