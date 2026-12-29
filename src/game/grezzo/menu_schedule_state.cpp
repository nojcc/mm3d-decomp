/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005af5cc (0x5AF5CC), of MenuScheduleState.cpp, which the location record of its allocation names: makes the
 * layout of the notebook's prompt, with its texture and its animations. Written from the game's code. */
#include "z3Dschedule.h"
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c814.h"
#include "source_locations.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// 47 words off: the order the names are loaded in and the registers.
void FUN_005af5cc(ScheduleScreen* self) {
    if (self->unk_050 == NULL) {
        self->unk_050 = (Unk63BADC*)FUN_001df978(D_0072F7F0, sizeof(Unk63BADC), LOC_MenuScheduleState_cpp_6836);
        new (self->unk_050) Unk63BADC();
    }

    self->promptLayout = (UiLayout*)LayoutManager::Get().CreateByName("Joker.Main.Play.SubMenu.UpEventMap");
    self->promptState = (UiAnimPlayer*)((Unk63C814*)self->promptLayout)->parts[0];

    SchedulePromptAnims anims = D_00620FC0;
    for (s32 i = 0; i < 3; i++) {
        self->unk_05C[i] = (UiAnim*)UiLayout_FindAnim(self->promptLayout, anims.names[i]);
    }

    UiAnimPlayer_Play(self->promptState, self->unk_05C[1], 0, self->unk_05C[1]->frameCount);
    self->prompt = SCHEDULE_PROMPT_NONE;
}
#endif
}
