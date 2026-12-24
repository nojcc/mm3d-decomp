/* RVCT 4.1 b1049 matched TU. */
/* The sound output's callbacks and the effects its mixes pass through (docs/sdk.md). No assert string names the file,
 * so the name is a placeholder. Written from the game's code. */
#include "sdk/sound.h"
#include "grezzo/os_scoped_lock.h"
#include "unk_voices.h"

#define SOUND_SAMPLES 160 // in each channel of a mix

static inline void RemoveEffects(Unk19347C* self, s32 i) {
    OsScopedLock lock(&self->lock);

    if (self->unk_34[i].unk_0 != NULL) {
        FUN_001d6628(self->unk_34[i].unk_0);
    }
    if (self->unk_34[i].unk_4 != NULL) {
        FUN_001d6780(self->unk_34[i].unk_4);
    }
    self->unk_34[i].unk_0 = NULL;
    self->unk_34[i].unk_4 = NULL;
    FUN_001d651c(&D_007C92B8, i, false);
}

extern "C" {

void FUN_001c18fc(Unk162EC0* self, s32 i, SoundMixFunc func, void* arg) {
    OsScopedLock lock(&self->lock);

    self->unk_14[i] = func;
    self->unk_1C[i] = arg;
    if (func != NULL) {
        FUN_001b470c(&D_007C1754, i, true);
    } else {
        FUN_001b470c(&D_007C1754, i, self->unk_30[i]);
    }
}

void FUN_001cb900(Unk19347C* self, s32 i) {
    RemoveEffects(self, i);
}

bool FUN_001d0360(Unk19347C* self, s32 i, Unk1D6628* effect) {
    if (effect == NULL) {
        return false;
    }
    RemoveEffects(self, i);
    OsScopedLock lock(&self->lock);
    self->unk_34[i].unk_0 = effect;
    FUN_001d6580(effect);
    FUN_001d651c(&D_007C92B8, i, true);
    return true;
}

bool FUN_001d0404(Unk19347C* self, s32 i, Unk1D6780* effect) {
    if (effect == NULL) {
        return false;
    }
    RemoveEffects(self, i);
    OsScopedLock lock(&self->lock);
    self->unk_34[i].unk_4 = effect;
    FUN_001d6674(effect);
    FUN_001d651c(&D_007C92B8, i, true);
    return true;
}

void FUN_001d63bc(Unk19347C* self, s32 i, s32* samples) {
    OsScopedLock lock(&self->lock);
    s32* channels[4] = { samples, samples + SOUND_SAMPLES, samples + SOUND_SAMPLES * 2, samples + SOUND_SAMPLES * 3 };

    if (self->unk_34[i].unk_0 != NULL) {
        FUN_001d9a80(self->unk_34[i].unk_0, channels);
    } else if (self->unk_34[i].unk_4 != NULL) {
        FUN_001d9b70(self->unk_34[i].unk_4, channels);
    }
}

void FUN_001d649c(Unk162EC0* self, s32 i, s32* samples) {
    if (self->unk_00) {
        OsScopedLock lock(&self->lock);

        if (self->unk_14[i] != NULL) {
            s32* channels[4] = { samples, samples + SOUND_SAMPLES, samples + SOUND_SAMPLES * 2,
                                 samples + SOUND_SAMPLES * 3 };

            self->unk_14[i](channels, SOUND_SAMPLES, self->unk_1C[i]);
        }
    }
}
}
