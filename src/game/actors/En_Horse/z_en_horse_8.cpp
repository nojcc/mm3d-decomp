/* armcc 5.04 b82 matched TU. */
/* FUN_002ea614 (0x2EA614): starts the next idle animation when the last one ends. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void FUN_002ea614(EnHorse* self, PlayState* play) {
    s32 anim;

    EnHorse_IdleAnimSounds(self, play);
    if (SkelAnime_Update(&self->skelAnime)) {
        anim = 13;
        if (self->skelAnime.unk_3C.animation == (AnimationHeader*)13) {
            anim = 26;
        }
        FUN_0046bf8c(&self->skelAnime, (AnimationHeader*)anim, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (AnimationHeader*)anim), 2, 0.0f);
    }
}
}
