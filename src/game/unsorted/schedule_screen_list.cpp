/* armcc 5.04 b82 NON_MATCHING. */
/* Two functions of the Bombers' Notebook's ScheduleScreen (include/z3Dschedule.h). ScheduleScreen_ListShow (0x5B3860)
 * shows the parts of the list and the entry its bits ask for, then plays an animation of the list.
 * ScheduleScreen_CompleteEvent (0x5B35E0) stamps an event whose steps are done. Written from the game's code; no
 * zeldaret counterpart, and no assert string names the file. */
#include "z3Dschedule.h"
#include "global.h"
#include "grezzo/class_0063c4d8.h"
#include "grezzo/class_0063c814.h"

extern "C" {

#ifdef NON_MATCHING
// About 12 words off: the game tests the item's event bit with two shifts (0x5B3888), and reads the list through other
// addresses.
void ScheduleScreen_ListShow(ScheduleScreen* self, UiScreenContext* context, s32 parts, const char* animName) {
    self->cursorsActive = (self->listItems[self->listIndex] & SCHEDULE_ITEM_EVENT) ? 1 : 2;

    if (parts & 1) {
        FUN_005f84b4(self->unk_078, self->listTop + 2);
    }
    if (parts & 2) {
        FUN_005b2330(self);
        FUN_005b3724(self);
    }
    if (parts & 4) {
        FUN_005aeddc(self);
    }
    if (parts & 8) {
        FUN_005ab48c(self, 0, 0xFF);
    }
    if (parts & 0x10) {
        ScheduleScreen_FillEntry(self, context, 1, 0);
    }
    if (parts & 0x20) {
        if (self->cursorsActive == 1) {
            Audio_PlaySfx(0x1000775);
        }
    }

    if (animName != NULL) {
        UiAnim* anim = UiLayout_FindAnim(self->list, animName);

        self->unk_248->speed = 1.0f;
        UiAnimPlayer_Play(self->unk_248, anim, 0, 0.0f);
    } else {
        UiAnim* anim = UiLayout_FindAnim(self->list, "plate_up_anim");

        UiAnimPlayer_SetAnim(self->unk_248, anim);
        FUN_0019294c(self->unk_248);
    }
}
#endif

#ifdef NON_MATCHING
// About 31 words off: registers.
bool ScheduleScreen_CompleteEvent(ScheduleScreen* self, u8 event) {
    ScheduleData* data = FUN_0018efd0();
    ScheduleEvent* entry = FUN_001c0f40(data, event);

    FUN_005b5144(data, event);

    if (entry->flags & SCHEDULE_EVENT_DONE_LAST) {
        if (!(*FUN_001c10c8(data, entry->steps[entry->stepCount - 1]) & SCHEDULE_STEP_STAMPED)) {
            return false;
        }
    } else {
        u32 count = 0;

        if (event != 0xFF) {
            ScheduleData* schedule = FUN_0018efd0();
            ScheduleEvent* eventData = FUN_001c0f40(schedule, event);
            s32 i;

            FUN_005b5144(schedule, event);

            for (i = 0; i < eventData->stepCount; i++) {
                s32 step = eventData->steps[i];

                if (step != SCHEDULE_STEP_NONE && (*FUN_001c10c8(schedule, step) & SCHEDULE_STEP_STAMPED)) {
                    count++;
                }
            }
        }

        if (entry->stepCount > count) {
            return false;
        }
    }

    s32 index = FUN_005aa0a0(self, event);

    if (index < 0) {
        return false;
    }

    UiAnimPlayer_Play(self->unk_0A0[index * 4 + 2], self->unk_130, 0, 0.0f);
    FUN_001c1090(data, event);
    Audio_PlaySfx(0x10007DD);
    return true;
}
#endif
}
