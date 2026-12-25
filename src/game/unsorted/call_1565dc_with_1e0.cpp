/* armcc 5.04 b82 matched TU. */
/* FUN_001565c0 (0x1565C0): calls FUN_001565dc with its second argument, N and word N of the array at +0x1E0. Written
 * from the game's code. */
#include "grezzo/gpu_command_buffer.h"

typedef struct Unk1565C0 {
    /* 0x0 */ char unk_0[0x1E0];
    /* 0x1E0 */ struct Unk1565DC* unk_1E0[1];
} Unk1565C0;

extern "C" {

void FUN_001565c0(Unk1565C0* self, Unk140E10* arg1, s32 index) {
    FUN_001565dc(arg1, index, self->unk_1E0[index]);
}
}
