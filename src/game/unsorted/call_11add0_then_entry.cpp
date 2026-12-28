/* armcc 5.04 b82 matched TU. */
/* FUN_00129264 (0x129264): calls FUN_0011add0 with its second argument, then FUN_00129288 with the name of the current
 * display buffer (names[index]). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_0011add0(void* arg); // 0x11ADD0

void FUN_00129264(Unk1254B0* self, void* arg) {
    FUN_0011add0(arg);
    FUN_00129288(self->names[self->index]);
}
}
