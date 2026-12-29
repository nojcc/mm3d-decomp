/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * FUN_001ca3e4 (0x1CA3E4) is AudioOcarina_ResetAndMute with AudioOcarina_ResetStaffs, which the constructor (0x1CA47C)
 * does too. MM3D's differences: the banks are muted with no test of the audio spec (0x1CA41C), the two volumes aren't
 * restored at the end, and the songs have one array of words to clear, where mm has two arrays (0x1CA468). */
#include "global.h"

static inline void AudioOcarina_ResetStaffs(OcarinaMgr* self) {
    u8 songIndex;

    self->playingStaff.buttonIndex = OCARINA_BTN_INVALID;
    self->playingStaff.state = 0xFF;
    self->playingStaff.pos = 0;

    self->playbackStaff.buttonIndex = OCARINA_BTN_INVALID;
    self->playbackStaff.state = 0;
    self->playbackStaff.pos = 0;

    self->recordingStaff.buttonIndex = OCARINA_BTN_INVALID;
    self->recordingStaff.state = 0xFF;
    self->recordingStaff.pos = 0;

    self->unk_69 = 0;
    self->unk_1C0 = 0;

    for (songIndex = 0; songIndex < OCARINA_SONG_MAX; songIndex++) {
        self->unk_150[songIndex] = 0;
    }

    self->unk_30 = 0;
}

extern "C" {

void FUN_001ca3e4(OcarinaMgr* self) {
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_4C = 0;
    self->unk_48 = 0xFFFF;
    FUN_0012b8c8(self, 0);
    FUN_001e11e8(0x10007E5);
    FUN_0018a728(0);
    self->unk_23 = 0;
    self->unk_2C = 0;
    self->unk_87 = 0;
    self->ocarinaFlags = 0;
    AudioOcarina_ResetStaffs(self);
}
}
