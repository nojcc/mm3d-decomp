/* armcc 5.04 b82 matched TU. */
/* mm's sound-effect calls, which in MM3D call a method of a singleton (include/z3Daudio.h). No assert string names
 * the file. */
#include "global.h"

void Audio_PlaySfx(u32 sfxId) {
    SfxPlayMgr::Get().PlaySfx(sfxId);
}

void SfxPlayMgr::FUN_001bafb8(s32 frames) {
    unk_648.Stop(frames);
}

void FUN_001e11e8(u32 sfxId) {
    SfxStopMgr::Get().StopById(sfxId);
}

void AudioSfx_StopByPos(Vec3f* pos) {
    SfxStopMgr::Get().StopByPos(pos);
}

void AudioSfx_StopByPosAndId(Vec3f* pos, u32 sfxId) {
    SfxStopMgr::Get().StopByPosAndId(sfxId, pos);
}

// armcc inlines the two calls (both defined above in this file), as in the game.
void Audio_PlaySfx_MessageCancel(void) {
    Audio_PlaySfx(0x1000776); // NA_SE_SY_CANCEL
    FUN_001e11e8(0x1000784);  // AudioSfx_StopById(NA_SE_SY_MESSAGE_PASS)
}

void Audio_PlaySfx_MessageDecide(void) {
    Audio_PlaySfx(NA_SE_SY_DECIDE);
    FUN_001e11e8(0x1000784); // AudioSfx_StopById(NA_SE_SY_MESSAGE_PASS)
}

extern "C" {

SfxPlayMgr* FUN_0017f678(void) {
    return &SfxPlayMgr::Get();
}

// The message window's slot at 0x63D16C (a secondary vtable, so the first argument is not used).
void FUN_00615574(void* self, u32 sfxId) {
    SfxPlayMgr::Get().PlaySfx(sfxId);
}
}

void FUN_001e5c2c(s32 arg) {
    SfxStopMgr::Get().unk_1B28 = arg;
}

#ifdef NON_MATCHING
// The game builds the field's address in r1 and the masked value in r0; b82 swaps the two.
void FUN_0022a628(s32 arg) {
    SfxStopMgr::Get().unk_1B24 = arg & 0x7F;
}
#endif
