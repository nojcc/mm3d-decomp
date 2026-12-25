/* RVCT 4.1 b1049 matched TU. */
/* FUN_00156158 (0x156158): drops every frame of the list, last one first, making its callbacks before it goes. When
 * FUN_00166aa0 could make one call for all of them, they are not made again. Matches only on RVCT 4.1. No assert string
 * names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/frame_list.h"

extern "C" {

void FUN_00156158(Unk1669F0* self) {
    bool done = FUN_00166aa0(self, 0);

    for (;;) {
        if (self->frames.count == 0) {
            return;
        }
        Unk1669F0Frame* frame = (Unk1669F0Frame*)self->frames.head.prev;

        if (done) {
            frame->hasCallbacks = false;
        }
        frame->RunCallbacks();
        frame->callbacks.Erase(frame->callbacks.Begin(), frame->callbacks.End());
        self->frames.Remove(&frame->link);
    }
}
}
