/* armcc 5.04 b82 matched TU. */
/* FUN_00145880 (0x145880): starts the player at +0x530 and keeps its argument; returns whether it failed. Written
 * from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00145880(SfxPlayMgr* self, OcarinaMgrUnk00* handle, s32 sfxId) {
    s32 ret = FUN_0017bf64(self->unk_530, (Unk193F34**)handle, sfxId, 0);

    self->unk_6E8 = sfxId;
    self->unk_6E4 = 1.0f;
    self->unk_6EC = false;
    return (u8)ret == 0;
}
}
