/* armcc 5.04 b82 matched TU. */
/* FUN_001078ac (0x1078AC): DisplayBoardManager.cpp's setup, done once: clears the object's arrays, then makes its draw
 * lists, texture samplers and drawers. The game stores NULL at +0x34 (0x1079AC) before it stores the first list there.
 * Written from the game's code. */
#include <new>
#include <string.h>
#include "global.h"
#include "grezzo/class_0063a44c.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"

extern "C" {

void FUN_001078ac(Unk63A44C* self) {
    u32 i;

    if (self->initialized) {
        return;
    }

    memset(self->queueCounts, 0, sizeof(self->queueCounts));
    memset(self->lists, 0, sizeof(self->lists));
    memset(self->lists2, 0, sizeof(self->lists2));
    memset(self->samplers, 0, sizeof(self->samplers));
    memset(self->samplers2, 0, sizeof(self->samplers2));
    memset(self->drawers, 0, sizeof(self->drawers));
    memset(self->drawers2, 0, sizeof(self->drawers2));
    memset(self->drawers3, 0, sizeof(self->drawers3));
    memset(self->queues, 0, sizeof(self->queues));
    memset(self->priorities, 0, sizeof(self->priorities));
    memset(self->unk_6578, 0, sizeof(self->unk_6578));
    memset(self->unk_6598, 0, sizeof(self->unk_6598));
    memset(self->unk_9598, 0, sizeof(self->unk_9598));

    self->list = NULL;
    self->list =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_DisplayBoardManager_cpp_165)) Unk79CEC0(&D_0061FE10);
    FUN_001f1a94(self->list);

    for (i = 0; i < BOARD_COUNT; i++) {
        self->lists[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_DisplayBoardManager_cpp_171)) Unk79CEC0(&D_0061FF28);
        FUN_001f1a94(self->lists[i]);
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->lists2[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_DisplayBoardManager_cpp_178)) Unk79CEC0(&D_00620040);
        FUN_001f1a94(self->lists2[i]);
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->samplers[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_DisplayBoardManager_cpp_185)) Unk1F202C();
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->samplers2[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_DisplayBoardManager_cpp_192)) Unk1F202C();
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->drawers[i] = FUN_00167120(FUN_001df8b8(), self->list, NULL, 1);
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->drawers2[i] = FUN_00167120(FUN_001df8b8(), self->lists[i], NULL, 0);
    }
    for (i = 0; i < BOARD_COUNT; i++) {
        self->drawers3[i] = FUN_00167120(FUN_001df8b8(), self->lists2[i], NULL, 0);
    }
    self->initialized = 1;
}
}
