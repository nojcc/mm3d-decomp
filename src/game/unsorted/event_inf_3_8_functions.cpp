/* armcc 5.04 b82 matched TU. */
/* FUN_002cf5b0 (0x2CF5B0): sets the function at +0x70C to FUN_002cf530 when event flag 3, 0x08 is set. FUN_0038250c
 * (0x38250C): sets the function at +0x70C to FUN_002cf530 and the one at +0x144 to FUN_00464170 when event flag 3,
 * 0x08 is set. Written from the game's code. */
#include "global.h"

typedef struct Unk2CF5B0 {
    /* 0x0 */ char unk_0[0x70C];
    /* 0x70C */ void (*unk_70C)(void);
} Unk2CF5B0;

typedef struct Unk38250C {
    /* 0x000 */ char unk_000[0x144];
    /* 0x144 */ void (*unk_144)(void);
    /* 0x148 */ char unk_148[0x5C4];
    /* 0x70C */ void (*unk_70C)(void);
} Unk38250C;

extern "C" {

void FUN_002cf530(void); // 0x2CF530, not read yet

void FUN_002cf5b0(Unk2CF5B0* self) {
    if (gCommonData.save.eventInf[3] & 8) {
        self->unk_70C = FUN_002cf530;
    }
}

void FUN_002cf530(void); // 0x2CF530, not read yet
void FUN_00464170(void); // 0x464170, not read yet

void FUN_0038250c(Unk38250C* self) {
    if (gCommonData.save.eventInf[3] & 8) {
        self->unk_70C = FUN_002cf530;
        self->unk_144 = FUN_00464170;
    }
}
}
