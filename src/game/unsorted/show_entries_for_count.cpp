/* armcc 5.04 b82 matched TU. */
/* FUN_005f04f0 (0x5F04F0): shows its entries for a count and an offset. Written from the game's code. Its
 * first slot is the one Unk63C168_GetFirstSlot gives, worked out in place (0x5F0518 to 0x5F0550). */
#include "global.h"
#include "grezzo/class_0063c168.h"
#include "grezzo/ui_layouts.h"

extern "C" {

void FUN_005f04f0(Unk63C168* self, s32 count, s32 offset) {
    s32 first;
    s32 i;

    self->unk_2D0 = count;
    self->unk_2D4 = offset;
    UiWidget_SetVisible(&self->unk_18C->place, 1);
    first = self->unk_2D4 + 2;
    if (self->unk_2D0 >= 4) {
        if (self->unk_2D0 + self->unk_2D4 < 3) {
            if (self->unk_2D4 <= -3) {
                first = 0;
            }
        } else if (self->unk_2D4 > -3) {
            first = 5 - self->unk_2D0;
        } else {
            first = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (i < count) {
            s32 frame = i + offset;

            if (frame < 0) {
                frame = 3 - frame;
            }
            UiAnimPlayer_SetAnim(self->switchFloorNoPlayers[i], self->switchDispFPosAnims[i + first]);
            UiAnimPlayer_SetFrame(self->switchFloorNoPlayers[i], frame);
        } else {
            UiAnimPlayer_SetAnim(self->switchFloorNoPlayers[i], NULL);
        }
    }
    if (count < 2) {
        self->unk_2C1 = 1;
    }
}
}
