/* armcc 5.04 b82 matched TU. */
/* FUN_0017ffd4 (0x17FFD4): applies the animation to every member of the layout's group. Written from the game's
 * code. */
#include "global.h"

struct Unk17FFD4G {
    char x[16];
    void** items;
    s32 count;
};
struct Unk17FFD4 {
    char x[12];
    Unk17FFD4G* group;
    f32 frame;
};

extern "C" {

void FUN_0017ffd4(Unk17FFD4* self, void* arg) {
    s32 i;

    if (arg != NULL && self->group != NULL) {
        for (i = 0; i < self->group->count; i++) {
            FUN_00198838(self->group->items[i], arg, self->frame);
        }
    }
}
}
