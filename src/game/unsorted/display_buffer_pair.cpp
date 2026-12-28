/* armcc 5.04 b82 matched TU. */
/* FUN_00115d58 (0x115D58): once, names two display buffers, allocates each with the format, size and place given, and
 * keeps their addresses. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_00115d58(Unk1254B0* self, u32 format, s32 width, s32 height, u32 location) {
    if (!self->initialized) {
        self->width = width;
        self->format = format;
        self->height = height;
        self->location = location;
        FUN_001297d8(2, self->names);
        FUN_00129288(self->names[0]);
        FUN_00129390(format, width, height, location);
        FUN_00129910(0x600, &self->addresses[0]);
        FUN_00129288(self->names[1]);
        FUN_00129390(format, width, height, location);
        FUN_00129910(0x600, &self->addresses[1]);
        FUN_00129288(0);
        self->initialized = true;
    }
}
}
