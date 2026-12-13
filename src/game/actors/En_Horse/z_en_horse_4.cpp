/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * func_80883CB0, in its own unit so the one-caller statics in the other horse units stay inlined.
 * MM3D's: the idle animation is index 0 of sAnimationHeaders[type], and the change is FUN_0046bf8c
 * from FUN_00240c08's last frame. The last frame is kept as an s32 so the return is used whole. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void func_80883CB0(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    EnHorse_IdleAnimSounds(self, play);
    if (SkelAnime_Update(&self->skelAnime)) {
        s32 endFrame;

        self->animIndex = ENHORSE_ANIM_IDLE;
        endFrame = FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]);
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f, endFrame,
                     ANIMMODE_ONCE, 0.0f);
    }
}
}
