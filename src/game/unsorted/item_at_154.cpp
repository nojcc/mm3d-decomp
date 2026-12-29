/* armcc 5.04 b82 matched TU. */
/* FUN_001b41e4 (0x1B41E4): item index of the pointer array at +0x154, or NULL when index is not under the count at
 * +0x158 (callers 0x198838, 0x600214, 0x600614). The guard is written as an early NULL return for count <= index; the
 * opposite test orders the two conditional instructions the other way. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "grezzo/class_0063ab30.h"

extern "C" UiWidget* FUN_001b41e4(UiLayout* self, s32 index) {
    if (self->entryCount <= index) {
        return NULL;
    }
    return self->entries[index];
}
