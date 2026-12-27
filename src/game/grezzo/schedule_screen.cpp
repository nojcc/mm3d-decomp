/* armcc 5.04 b82 matched TU. */
/* The Bombers' Notebook's screen (ScheduleScreen, include/z3Dschedule.h; vtable 0x63A3DC): slot 9. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

extern "C" void ScheduleScreen_Draw(ScheduleScreen* self, UiScreenContext* context) {
    PlayState* play = context->owner->gameState;

    if (play == NULL || play->unk_13D != 4) {
        return;
    }
    if (self->topBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topBackground, 2, 0);
    }
    if (self->touchBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, 4, 0);
    }
    if (self->drawTop != NULL) {
        (self->*self->drawTop)(context);
    }
    if (self->drawTouch != NULL) {
        (self->*self->drawTouch)(context);
    }
    if (self->titleBar != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->titleBar, 2, 0);
    }
    if (self->prompt != 0xFF || self->promptState->playing) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->promptLayout, 2, 1);
    }
}

// Slot 8. The title bar shows no day, and 6:00, while the clock is stopped.
#ifdef NON_MATCHING
// About 20 words off. It matches with the play state tested in a helper that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void ScheduleScreen_Update(ScheduleScreen* self, UiScreenContext* context) {
    UiOwner* owner = context->owner;
    f32 step = owner->step;

    if (owner->gameState != NULL) {
        u32 latched = self->latched;
        u32 latch = self->latch;

        self->latch = 0;
        self->latchedNew = latch & ~latched;
        self->latched = latch;
        if (self->topBackground != NULL) {
            UiLayout_Calc(self->topBackground, step);
        }
        if (self->touchBackground != NULL) {
            UiLayout_Calc(self->touchBackground, step);
        }
        if (self->updateTop != NULL) {
            (self->*self->updateTop)(context);
        }
        if (self->updateTouch != NULL) {
            (self->*self->updateTouch)(context);
        }
        ScheduleScreen_UpdateCommon(self, context);

        PlayState* play = owner->gameState;

        if (play != NULL && play->unk_13D == 4) {
            if (self->titleBar != NULL) {
                s32 day = gCommonData.save.day;
                s32 time = gCommonData.save.time;

                if (day <= 0 || Play_ClockStopped(play)) {
                    day = 0;
                    time = SCHEDULE_CLOCK_STOPPED_TIME;
                }
                UiTitleBar_SetDay((UiTitleBarLayout*)self->titleBar, day);
                UiTitleBar_SetTime(self->titleBar, time);
                UiLayout_Calc(self->titleBar, step);
            }
            Play_UiUpdated(play);
        }
    }
    if (self->topOverlay2Hidden && self->overlayTimer != 0.0f) {
        self->overlayTimer -= step;
    }
}
#endif
