/* armcc 5.04 b82. FUN_001695b8 is NON_MATCHING: see the comment on it. */
/* FUN_001695b8 (0x1695B8): keeps the item and shows its frame of the icon animation. Written from the game's code. */
#include "global.h"
#include "unk_1695b8.h"

extern "C" {

#ifdef NON_MATCHING
// About 11 words off. It matches with the frame set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_001695b8(Unk1695B8* self, UiWidget* widget, const Unk1695B8Info* info) {
    self->unk_180 = widget;
    self->info = *info;
    UiAnimPlayer_SetAnim(self->player, UiLayout_FindAnim(&self->layout, D_0017EA50));
    f32 frame = (s32)D_0061ED78[info->item];

    UiAnimPlayer_SetFrame(self->player, frame);
}
#endif
}
