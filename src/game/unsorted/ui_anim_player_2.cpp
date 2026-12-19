/* armcc 5.04 b82. */
/* UiAnimPlayer_SetFrame, in its own unit: defined beside UiAnimPlayer_Play (ui_anim_player.cpp), armcc inlines it
 * there, where the game calls it. No assert string names the file, so the name is a placeholder. Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off. The game puts the store of 0 straight after the frame-count test and the rest after it, and negates
// the frame before it moves the frame count into s1 for FUN_00224454; armcc places the store last and moves the
// count first (the last argument first).
void UiAnimPlayer_SetFrame(void* player, f32 frame) {
    UiAnimPlayer* self = (UiAnimPlayer*)player;
    UiAnim* anim = (UiAnim*)self->anim;

    if (anim != NULL) {
        f32 frameCount = anim->frameCount;

        if (frameCount > 0.0f) {
            if (self->mode) {
                if (frame < 0.0f) {
                    frame = frameCount - FUN_00224454(-frame, frameCount);
                }
                if (frame >= frameCount) {
                    frame = FUN_00224454(frame, frameCount);
                }
            } else {
                if (frame < 0.0f) {
                    frame = 0.0f;
                }
                if (frame > frameCount) {
                    frame = frameCount;
                }
            }
            self->frame = frame;
            self->unk_0A = true;
            return;
        }
    }
    self->frame = 0.0f;
}
#endif
}
