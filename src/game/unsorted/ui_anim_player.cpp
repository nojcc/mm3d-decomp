/* armcc 5.04 b82 matched TU. */
/* The layout's animation player (UiAnimPlayer, include/z3Dlayout.h; docs/ui.md). No assert string names the file, so
 * the name is a placeholder. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

void UiAnimPlayer_Play(void* player, void* anim, s32 mode, f32 frame) {
    UiAnimPlayer* self = (UiAnimPlayer*)player;

    self->anim = anim;
    self->mode = mode;
    UiAnimPlayer_SetFrame(self, frame);
    if (self->anim != NULL) {
        self->playing = true;
    }
    self->unk_0A = true;
}

void UiAnimPlayer_SetAnim(void* player, void* anim) {
    UiAnimPlayer* self = (UiAnimPlayer*)player;

    self->anim = anim;
    UiAnimPlayer_SetFrame(self, self->frame);
    if (self->anim == NULL) {
        self->playing = false;
    }
    self->unk_0A = true;
}

void FUN_0019294c(void* player) {
    UiAnimPlayer* self = (UiAnimPlayer*)player;

    UiAnimPlayer_SetFrame(self, 0.0f);
    self->playing = false;
    self->unk_0A = true;
}
}
