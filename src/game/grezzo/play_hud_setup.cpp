/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0016897c (0x16897C): sets up the top screen's clock and action buttons; the function at 0x14C3FC calls it. It
 * doesn't read play, which that call passes (0x14C69C). Written from the game's code. */
#include "unk_play_ccc4.h"
#include "grezzo/class_0063c674.h"
#include "grezzo/ui_layouts.h"

extern "C" {

#ifdef NON_MATCHING
// Unk63C6A4::vfunc_1C (0x5FA3F0) ends its setup the same way.
static inline void PlayActionIcon_Reset(PlayActionIcon* self) {
    FUN_00191df4(&self->layout.root.place, 0.0f);
    self->textNum = DO_ACTION_NONE;
    self->changeState = 0;
}

// 2 words off: 0x168A3C and 0x168A40 are the other way round. Unk63C198::vfunc_1C (0x5F2D4C) has the game's order
// here (0x5F2E94 to 0x5F2E9C) and holds the gyro widget's place in a local; without it that function does not match.
void FUN_0016897c(PlayHud* self, PlayState* play) {
    self->unk_22C = 1;
    self->opacity = 1.0f;

    UiAnimPlayer_Play(self->chatPlayer, self->chatAnims[1], 1, 0.0f);
    FUN_0019294c(self->chatPlayer);
    FUN_0017e5d8((Unk63C674*)self->eventTimerLayout);

    PlayActionIcon_Reset(self->aActionIcon);
    PlayActionIcon_Reset(self->bActionIcon);

    FUN_00191df4(&self->lastTimerGroup->place, 0.0f);
    FUN_00191df4(&self->gameTimerGroup->place, 0.0f);
    UiAnimPlayer_SetFrame(self->players[3], 0.0f);

    UiWidget_SetVisible(&self->minigameGroup->place, false);

    self->unk_19C = 0;
    UiWidgetPlace_SetAlpha(&self->gyroGroup->place, 0.0f);
}
#endif
}
