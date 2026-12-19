/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sound_source.c.
 * SoundSource_UpdateAll.
 * MM3D's: there is no projection. A source that runs out calls AudioSfx_StopByPos; one that is still
 * counting plays at its projected position when playSfxEachFrame is set.
 * SoundSource_PlaySfxAtFixedWorldPos (NON_MATCHING) inlines SoundSource_Add: the position is copied to projectedPos
 * and the duration is scaled to 30 fps (x 3/2, converted signed). */
#include "global.h"

extern "C" {

void SoundSource_UpdateAll(PlayState* play) {
    SoundSource* source = &play->soundSources[0];
    s32 i;

    for (i = 0; i < SOUND_SOURCE_COUNT; i++) {
        if (source->countdown != 0) {
            if (DECR(source->countdown) == 0) {
                AudioSfx_StopByPos(&source->projectedPos);
            } else if (source->playSfxEachFrame) {
                Audio_PlaySfx_AtPos(&source->projectedPos, source->sfxId);
            }
        }
        source++;
    }
}

#ifdef NON_MATCHING
// 16 words off, register allocation only: the game keeps the shared zero in r8 and the arguments in r7 and r6.
static void SoundSource_Add(PlayState* play, Vec3f* worldPos, s32 duration, u32 sfxId, u32 playSfxEachFrame) {
    s32 countdown;
    SoundSource* source;
    s32 smallestCountdown = 0xFFFF;
    SoundSource* backupSource = NULL;
    s32 i;

    source = &play->soundSources[0];
    for (i = 0; i < SOUND_SOURCE_COUNT; i++) {
        if (source->countdown == 0) {
            break;
        }

        // Store the sound source with the smallest remaining countdown
        countdown = source->countdown;
        if (countdown < smallestCountdown) {
            smallestCountdown = countdown;
            backupSource = source;
        }
        source++;
    }

    // If no sound source is available, replace the sound source with the smallest remaining countdown
    if (i >= SOUND_SOURCE_COUNT) {
        source = backupSource;
        AudioSfx_StopByPos(&source->projectedPos);
    }

    source->projectedPos = *worldPos;
    source->countdown = (s32)(duration * 3.0f / 2.0f + 0.5f);
    source->playSfxEachFrame = playSfxEachFrame;
    source->sfxId = sfxId;

    Audio_PlaySfx_AtPos(&source->projectedPos, sfxId);
}

void SoundSource_PlaySfxAtFixedWorldPos(PlayState* play, Vec3f* worldPos, s32 duration, u32 sfxId) {
    SoundSource_Add(play, worldPos, duration, sfxId, false);
}
#endif
}
