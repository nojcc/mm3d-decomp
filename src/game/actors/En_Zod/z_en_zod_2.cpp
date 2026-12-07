/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c: EnZod_UpdateAnimation,
 * which MM3D calls out of line from func_80BAFADC rather than inlining it (z_en_zod.cpp). Body unchanged but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

void EnZod_UpdateAnimation(EnZod* self) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->nextAnimIndex == self->curAnimIndex) {
            EnZod_ChangeAnim(self, self->curAnimIndex, ANIMMODE_ONCE);
            switch (self->curAnimIndex) {
                case ENZOD_ANIM_PLAYING_LENTO:
                    if (Rand_ZeroFloat(1.0f) < 0.2f) {
                        self->nextAnimIndex = ENZOD_ANIM_PLAYING_ANDANTINO;
                    }
                    break;

                case ENZOD_ANIM_PLAYING_ANDANTINO:
                    if (Rand_ZeroFloat(1.0f) < 0.8f) {
                        self->nextAnimIndex = ENZOD_ANIM_PLAYING_LENTO;
                    }
                    break;
            }

        } else {
            EnZod_ChangeAnim(self, self->nextAnimIndex, ANIMMODE_ONCE);
        }
        FUN_004cfab0(&self->skelAnime);
    }
}
}
