/* armcc 5.04 b82 matched TU. */
/* FUN_001565dc (0x1565DC): writes a texture unit's registers from what its third argument has at +8. Written from the
 * game's code; no assert string names the file. */
#include "grezzo/gpu_command_buffer.h"

typedef struct Unk1565DC {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8[0x24]; // FUN_001675b0 reads up to +0x23
} Unk1565DC;

extern "C" {

void FUN_001565dc(Unk140E10* self, s32 unit, Unk1565DC* arg2) {
    FUN_001675b0(self, unit, arg2->unk_8);
}
}
