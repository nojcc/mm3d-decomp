/* armcc 5.04 b82 matched TU. */
/* FUN_00474de0 (0x474DE0): calls the function at +0x16F8 of its first argument with its two arguments. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk474DE0 {
    /* 0x0000 */ char unk_0000[0x16F8];
    /* 0x16F8 */ void (*unk_16F8)(struct Unk474DE0* self, void* arg);
} Unk474DE0;

extern "C" {

void FUN_00474de0(Unk474DE0* self, void* arg) {
    self->unk_16F8(self, arg);
}
}
