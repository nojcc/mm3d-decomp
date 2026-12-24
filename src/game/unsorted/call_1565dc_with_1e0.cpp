/* armcc 5.04 b82 matched TU. */
/* FUN_001565c0 (0x1565C0): calls FUN_001565dc with its second argument, N and word N of the array at +0x1E0. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk1565C0 {
    /* 0x0 */ char unk_0[0x1E0];
    /* 0x1E0 */ void* unk_1E0[1];
} Unk1565C0;

extern "C" {

void FUN_001565dc(void* arg0, s32 index, void* arg2); // 0x1565DC, not read yet

void FUN_001565c0(Unk1565C0* self, void* arg1, s32 index) {
    FUN_001565dc(arg1, index, self->unk_1E0[index]);
}
}
