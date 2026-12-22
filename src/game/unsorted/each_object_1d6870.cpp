/* armcc 5.04 b82 matched TU. */
/* FUN_001cc548 (0x1CC548): calls FUN_001d6870 with its argument on each set object of its array, for the count at +8.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1CC548 {
    /* 0x0 */ void* objs[2];
    /* 0x8 */ s32 count;
} Unk1CC548;

extern "C" {

void FUN_001d6870(void* obj, void* arg); // 0x1D6870

void FUN_001cc548(Unk1CC548* self, void* arg) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->objs[i] != NULL) {
            FUN_001d6870(self->objs[i], arg);
        }
    }
}
}
