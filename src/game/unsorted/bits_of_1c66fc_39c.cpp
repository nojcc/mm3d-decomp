/* armcc 5.04 b82 matched TU. */
/* FUN_001cd398 (0x1CD398), FUN_001cd3ac (0x1CD3AC) and FUN_001cd3c0 (0x1CD3C0): bit 0x1000, 0x4000 or 0x40000000 of
 * what FUN_001c66fc returns for the member at +0x39C and a sound's id. Written from the game's code. */
#include "global.h"
#include "z3Daudio.h"

extern "C" {

u32 FUN_001cd398(SfxPlayMgr* self, u32 sfxId) {
    return FUN_001c66fc(&self->unk_39C, sfxId) & 0x1000;
}

u32 FUN_001cd3ac(SfxPlayMgr* self, u32 sfxId) {
    return FUN_001c66fc(&self->unk_39C, sfxId) & 0x4000;
}

u32 FUN_001cd3c0(SfxPlayMgr* self, u32 sfxId) {
    return FUN_001c66fc(&self->unk_39C, sfxId) & 0x40000000;
}
}
