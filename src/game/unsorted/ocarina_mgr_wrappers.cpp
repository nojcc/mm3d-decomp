/* armcc 5.04 b82 matched TU. */
/* mm's AudioOcarina_* calls (zeldaret/mm commit c632c7afa7c1, src/audio/code_8019AF00.c), which in MM3D call a method
 * of a singleton or read its fields (include/z3Docarina.h). No assert string names the file. */
#include "global.h"

void FUN_004e52e4(u32 ocarinaFlags) {
    OcarinaMgr::Get().FUN_0012be68(ocarinaFlags);
}

void AudioOcarina_SetInstrument(u8 ocarinaInstrumentId) {
    OcarinaMgr::Get().SetInstrument(ocarinaInstrumentId);
}

void AudioOcarina_SetPlaybackSong(s8 songIndexPlusOne, u8 playbackState) {
    OcarinaMgr::Get().SetPlaybackSong(songIndexPlusOne, playbackState);
}

OcarinaStaff* AudioOcarina_GetPlayingStaff(void) {
    OcarinaMgr& ocarina = OcarinaMgr::Get();

    if (ocarina.playingStaff.state < 0xFE) {
        ocarina.ocarinaFlags = 0;
    }
    return &ocarina.playingStaff;
}

OcarinaStaff* FUN_001cf240(void) {
    return &OcarinaMgr::Get().playbackStaff;
}

OcarinaStaff* FUN_001c9cbc(void) {
    return &OcarinaMgr::Get().recordingStaff;
}

void FUN_004bda38(void) {
    OcarinaMgr::Get().FUN_005a0364();
}

void FUN_004365b0(void) {
    OcarinaMgr::Get().FUN_005a030c();
}

void FUN_004bda94(s32 arg) {
    OcarinaMgr::Get().FUN_005a064c(arg);
}

void FUN_004dba58(void) {
    OcarinaMgr::Get().FUN_005a0700();
}

void FUN_004e5348(s32 arg) {
    OcarinaMgr::Get().FUN_005a070c(arg);
}

void FUN_004e53ac(s32 arg0, s32 arg1) {
    OcarinaMgr::Get().FUN_005a0754(arg0, arg1);
}

void FUN_004e5418(s32 arg) {
    OcarinaMgr::Get().FUN_005a07ec(arg);
}

void FUN_004fe21c(s32 arg0, s32 arg1) {
    OcarinaMgr::Get().FUN_005a0814(arg0, arg1);
}
