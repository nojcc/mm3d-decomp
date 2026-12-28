/* armcc 5.04 b82 matched TU. */
/* FUN_00115a30 (0x115A30): copies the object's buffer at +0xA8 into the targets mask picks: 0x400 the first, 0x401 the
 * third, 0x410 the second (only with unk_C5 set), and 0x402 all of them. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_00115a30(Unk1D6F7C* self, u32 mask) {
    u32 flags = 0x500;

    if (!self->unk_C5) {
        flags |= 1;
    }
    if (mask == 0x400 || mask == 0x402) {
        self->targets[0].source = self->unk_A8;
        FUN_001254b0(&self->targets[0], flags, 0, 0, 0);
        self->targets[0].source = NULL;
    }
    if (mask == 0x401 || mask == 0x402) {
        self->targets[2].source = self->unk_A8;
        FUN_001254b0(&self->targets[2], 0x500, 0, 0, 0);
        self->targets[2].source = NULL;
    }
    if (self->unk_C5 && (mask == 0x410 || mask == 0x402)) {
        self->targets[1].source = self->unk_A8;
        FUN_001254b0(&self->targets[1], 0x500, 0, 0, 0);
        self->targets[1].source = NULL;
    }
}
}
