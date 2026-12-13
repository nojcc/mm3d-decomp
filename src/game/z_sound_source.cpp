/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sound_source.c.
 * SoundSource_UpdateAll.
 * MM3D's: there is no projection. A source that runs out calls AudioSfx_StopByPos; one that is still
 * counting plays at its projected position when playSfxEachFrame is set. */
#include "global.h"

extern "C" {

void AudioSfx_StopByPos(Vec3f* pos); // 0x1F2C90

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
}
