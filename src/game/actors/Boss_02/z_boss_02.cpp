/* armcc 5.04 b82 matched TU. */
/* FUN_0034664c (0x34664C), called by the functions of actor 0xCC, mm's Boss_02 (Twinmold). mm has no counterpart.
 * Written from the game's code; no assert string names the file. FUN_002d376c is in z_boss_02_2.cpp, as armcc would
 * inline it. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_0034664c(Boss02* self, PlayState* play, s32 index, s32 loop, f32 arg4, f32 morphFrames) {
    self->unk_90E8 = index;
    if (index >= 0) {
        SkelAnime* skelAnime = &self->skelAnime;

        skelAnime->unk_89 = true;
        u8 mode = loop ? ANIMMODE_LOOP : ANIMMODE_ONCE;
        FUN_0046bf8c(skelAnime, (AnimationHeader*)index, 1.5f, 0.0f, FUN_00240c08(skelAnime, (AnimationHeader*)index),
                     mode, morphFrames);
    } else {
        FUN_002d376c(self, play, morphFrames);
    }
}
}
