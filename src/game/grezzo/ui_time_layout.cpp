/* armcc 5.04 b82 matched TU. */
/* Day and time layouts (UiTimeLayout, include/grezzo/ui_layouts.h). No assert string names the file, so the name is a
 * placeholder. No zeldaret counterpart. */
#include "grezzo/ui_layouts.h"

static inline bool UiAnimPlayer_IsPlaying(UiAnimPlayer* player, void* anim) {
    return player->anim == anim && player->playing;
}

extern "C" {

void FUN_005f3fb4(UiLayout* layout, u16 time, s32 flag) {
    s32 hour = time * (24.0f / 0x10000);
    s32 minute = (u16)(time - hour * (0x10000 / 24.0f)) * (24.0f * 60.0f / 0x10000);

    if (flag && hour < 6) {
        hour += 24;
    }
    FUN_005f4ca0(layout, hour, minute);
}

void FUN_005f4370(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    UiAnimPlayer_Play(self->players[0], self->inAnim, 0, 0.0f);
    UiAnimPlayer_Play(self->players[1], self->dayInAnims[self->day], 0, 0.0f);
}

void FUN_005f43d8(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    UiAnimPlayer_Play(self->players[0], self->outAnim, 0, 0.0f);
    UiAnimPlayer_Play(self->players[1], self->dayOutAnims[self->day], 0, 0.0f);
}

u16 FUN_005f4424(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    return self->hour * (0x10000 / 24.0f) + self->minute * (0x10000 / (24.0f * 60.0f));
}

s32 FUN_005f4320(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;
    s32 hour;

    if (self->day >= 2 && self->hour >= 29) {
        return false;
    }
    hour = self->hour + 1;
    if (self->day >= 2) {
        if (hour >= 30) {
            hour = 29;
        }
    } else if (hour > 30) {
        return false;
    }
    FUN_005f4ca0(layout, hour, 0);
    return true;
}

#ifdef NON_MATCHING
// 3 words off: the game loads minute before targetMinute for the second test; armcc the other way round. Writing
// that test the other way round fixes the loads but not the cmp's operand order (1 off).
s32 FUN_005f40d8(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;
    s32 hour;
    s32 minute;

    if (self->hour == self->targetHour && self->minute == self->targetMinute) {
        return false;
    }
    hour = self->hour - 1;
    minute = 0;
    if (self->targetHour >= hour) {
        hour = self->targetHour;
        minute = self->targetMinute;
    }
    FUN_005f4ca0(layout, hour, minute);
    return true;
}
#endif

#ifdef NON_MATCHING
static inline void UiWidget_SetTranslateX(UiWidgetPlace* place, f32 x) {
    if (place->translate.x != x) {
        place->translate.x = x;
        place->flags |= UI_WIDGET_TRANSLATE_X;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_X;
        if (x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
    }
}

// 19 words off: the same operations, scheduled differently (the game subtracts the bar's ends and converts both
// arguments before it multiplies by 1/24; armcc loads 1/24 first and multiplies as soon as it can).
void FUN_005f4a9c(UiLayout* layout, s32 hour, s32 minute) {
    UiTimeLayout* self = (UiTimeLayout*)layout;
    f32 hourWidth = (self->barEndX - self->barStartX) / 24.0f;

    UiWidget_SetTranslateX(&self->hand->place, self->barStartX + (hourWidth * (hour - 6) + hourWidth / 60.0f * minute));
}
#endif

void FUN_005f4c68(UiLayout* layout, s32 day) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    if (day < 0) {
        day = 0;
    } else if (day > 2) {
        day = 2;
    }
    self->day = day;
    UiAnimPlayer_SetFrame(self->dayPlayer, day * 2);
}

void FUN_005f4c94(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    FUN_005f4ca0(layout, self->targetHour, self->targetMinute);
}

#ifdef NON_MATCHING
// 5 words off: the game loads outAnim before the player's anim for the first test (r3, r2); armcc the other way round.
// Writing the tests the other way round moves the difference to the second test.
int FUN_005f445c(UiLayout* layout) {
    UiTimeLayout* self = (UiTimeLayout*)layout;

    return UiAnimPlayer_IsPlaying(self->players[0], self->outAnim) ||
           UiAnimPlayer_IsPlaying(self->players[1], self->dayOutAnims[self->day]);
}
#endif
}
