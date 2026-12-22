/* armcc 5.04 b82 matched TU. */
/* FUN_0032ce1c (0x32CE1C): sets the halfword at +0x250 of its second argument to 1 and clears its word at +0x144.
 * FUN_0032ce34 (0x32CE34): clears the halfword at +0x250 of its second argument and sets its function at +0x144 to
 * FUN_003fac1c. Written from the game's code. */
#include "global.h"

typedef struct Unk32CE1C {
    /* 0x0 */ char unk_0[0x144];
    /* 0x144 */ void* unk_144;
    /* 0x148 */ char unk_148[0x108];
    /* 0x250 */ s16 unk_250;
} Unk32CE1C;

extern "C" {

void FUN_0032ce1c(void* arg0, Unk32CE1C* self) {
    self->unk_250 = 1;
    self->unk_144 = NULL;
}

void FUN_003fac1c(void); // 0x3FAC1C, not read yet

void FUN_0032ce34(void* arg0, Unk32CE1C* self) {
    self->unk_250 = 0;
    self->unk_144 = (void*)FUN_003fac1c;
}
}
