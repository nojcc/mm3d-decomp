/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * Unk7CE458::FUN_0021b168 (0x21B168), mm's Audio_PlaySfx_AtPosForMetalEffectsWithSyncedFreqAndVolume, with
 * Audio_SetSyncedSfxFreqAndVolume inlined. MM3D's: PlaySfx takes the scales by value, arg2, where mm has phi_v0, is
 * tested ahead of freqVolParam (0x21B21C), and freqVolParam is compared with phi_f0 the other way round (0x21B220). The
 * volume is worked out in floats (0x21B25C), where mm's 0.7 and 0.3 are doubles. */
#include "global.h"
#include "unk_7ce458.h"

#ifdef NON_MATCHING
// mm's Audio_SetSyncedSfxFreqAndVolume.
static inline f32 SetSyncedSfxFreqAndVolume(Unk7CE458* self, f32 freqVolParam) {
    f32 ret = 1.0f;

    if (freqVolParam > 6.0f) {
        self->sfxSyncedVolume = 1.0f;
        self->sfxSyncedFreq = 1.1f;
    } else {
        ret = freqVolParam / 6.0f;
        self->sfxSyncedVolume = ret * (1.0f - 0.775f) + 0.775f;
        self->sfxSyncedFreq = (ret * 0.2f) + 0.9f;
    }

    return ret;
}

// 10 words off: the registers of the sound and the position.
void Unk7CE458::FUN_0021b168(Vec3f* pos, u32 sfxId, s32 arg2, f32 freqVolParam) {
    f32 sp2C;
    f32 phi_f0;
    u32 metalSfxId = 0;

    sp2C = SetSyncedSfxFreqAndVolume(this, freqVolParam);
    PlaySfx(sfxId, pos, 4, sfxSyncedFreq, sfxSyncedVolume, 0, -1);

    if ((sfxId & 0xF0) == 0xB0) {
        phi_f0 = 0.3f;
        sp2C = 1.0f;
    } else {
        phi_f0 = 1.1f;
    }

    if (arg2 != 0) {
        if (freqVolParam > phi_f0) {
            if ((sfxId & 0x1FF) < 0x80) {
                metalSfxId = 0x1000067;
            } else if ((sfxId & 0x1FF) < 0xF0) {
                metalSfxId = 0x1000068;
            }

            if (metalSfxId != 0) {
                sfxSyncedVolumeForMetalEffects = (sp2C * 0.7f) + 0.3f;
                PlaySfx(metalSfxId, pos, 4, sfxSyncedFreq, sfxSyncedVolumeForMetalEffects, 0, -1);
            }
        }
    }
}
#endif
