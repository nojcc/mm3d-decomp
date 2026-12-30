/* armcc 5.04 b82 matched TU. */
/* FUN_00145880 (0x145880): starts the player at +0x530 and keeps its argument; returns whether it failed. Written
 * from the game's code.
 * FUN_00609d9c (0x609D9C) starts the sound into the manager's own handle and fades it to a volume, which it keeps; the
 * sound's top flag chooses which of two functions starts it (0x609DC8). The game clears unk_6EC twice on one path
 * (0x609DE0, 0x609E00). */
#include "global.h"

extern "C" {

s32 FUN_00145880(SfxPlayMgr* self, OcarinaMgrUnk00* handle, s32 sfxId) {
    s32 ret = FUN_0017bf64(self->unk_530, (Unk193F34**)handle, sfxId, 0);

    self->unk_6E8 = sfxId;
    self->unk_6E4 = 1.0f;
    self->unk_6EC = false;
    return (u8)ret == 0;
}

s32 FUN_00609d9c(SfxPlayMgr* self, f32 volume, s32 sfxId) {
    u32 flags = FUN_001c66fc(&self->unk_39C, sfxId);
    s32 ret;

    self->unk_6E8 = sfxId;
    self->unk_6E4 = volume;
    self->unk_6EC = false;
    if (flags & 0x80000000) {
        ret = FUN_00193ce4(self->unk_530, &self->unk_648.sound.owner, sfxId, NULL);
    } else {
        ret = FUN_0017bf64(self->unk_530, &self->unk_648.sound.owner, sfxId, 0);
        self->unk_6EC = false;
    }
    self->unk_648.Fade(volume, 0);
    return (u8)ret == 0;
}
}
