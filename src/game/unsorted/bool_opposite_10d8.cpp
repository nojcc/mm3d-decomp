/* armcc 5.04 b82 matched TU. */
/* FUN_0010845c (0x10845C): calls FUN_0010846c on the object at +0x10D8 with the opposite of its second argument.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk10845C {
    /* 0x0 */ char unk_0[0x10D8];
    /* 0x10D8 */ void* unk_10D8;
} Unk10845C;

extern "C" {

void FUN_0010846c(void* obj, bool arg); // 0x10846C, not read yet

void FUN_0010845c(void* obj, bool arg1) {
    FUN_0010846c(((Unk10845C*)obj)->unk_10D8, !arg1);
}
}
