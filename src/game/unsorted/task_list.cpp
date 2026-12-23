/* armcc 5.04 b82 matched TU. */
/* FUN_00157cb8 (0x157CB8): runs its tasks until the last is done. Written from the game's code. */
#include "global.h"

struct Unk1421C8 {
    void* arg;
    s32 count;
    s32 (*tasks[20])(void*);
    s32 index;
};
static inline void Step(Unk1421C8* self) {
    s32 result;

    do {
        result = self->tasks[self->index](self->arg);
        if (result == 1) {
            return;
        }
        if (result != 2 && result != 3) {
            return;
        }
        self->index++;
        if (result != 3) {
            return;
        }
    } while (self->index < self->count);
}

extern "C" {

void FUN_00157cb8(Unk1421C8* self) {
    while (true) {
        if (self->index >= self->count) {
            return;
        }
        Step(self);
    }
}
}
