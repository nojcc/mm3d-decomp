/* armcc 5.04 b82 matched TU. */
/* Input_ReadTouch (0x11618C): reads the stylus and keeps its position, whether it is held, pressed or released, and a
 * repeat of the press while it stays down. Written from the game's code. */
#include "global.h"

extern "C" {

void Input_ReadTouch(TouchInput* self) {
    TouchPanelStatus status;

    if (TouchPanelReader_ReadLatest(self->reader, &status)) {
        if (status.touched) {
            self->status.x = status.x;
            self->status.y = status.y;
        }
        self->status.touched = status.touched;
    }

    u16 repeat = 0;
    u16 held = self->status.touched;
    u16 prev = self->held;

    self->held = held;
    self->pressed = held & ~prev;
    self->released = prev & ~held;
    if (held == 0) {
        self->repeatTimer = 0;
        self->holdTimer = 0;
    } else if (self->pressed != 0) {
        repeat = self->pressed;
        self->holdTimer = 0;
        self->repeatTimer = 0;
    } else if (self->holdTimer < 12) {
        self->holdTimer++;
    } else {
        self->repeatTimer++;
        if (self->repeatTimer >= 3) {
            repeat = self->held;
            self->repeatTimer = 0;
        }
    }
    self->repeat = repeat;
}
}
