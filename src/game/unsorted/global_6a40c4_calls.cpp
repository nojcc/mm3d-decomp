/* armcc 5.04 b82 matched TU. */
/* FUN_0019137c and FUN_001ad5c0 (0x19137C, 0x1AD5C0): call the function at +4 and +0 of D_006A40C4 with their
 * argument. Written from the game's code. */
#include "global.h"

typedef struct Unk6A40C4 {
    /* 0x0 */ void (*unk_0)(void* arg);
    /* 0x4 */ void (*unk_4)(void* arg);
} Unk6A40C4;

extern "C" {

extern Unk6A40C4 D_006A40C4;

void FUN_0019137c(void* arg) {
    D_006A40C4.unk_4(arg);
}

void FUN_001ad5c0(void* arg) {
    D_006A40C4.unk_0(arg);
}
}
