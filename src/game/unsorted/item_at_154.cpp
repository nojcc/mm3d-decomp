/* armcc 5.04 b82 matched TU. */
/* FUN_001b41e4 (0x1B41E4): item index of the pointer array at +0x154, or NULL when index is not under the count at
 * +0x158 (callers 0x198838, 0x600214, 0x600614). The guard is written as an early NULL return for count <= index; the
 * opposite test orders the two conditional instructions the other way. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1B41E4 {
    /* 0x000 */ char unk_000[0x154];
    /* 0x154 */ void** items;
    /* 0x158 */ s32 count;
} Unk1B41E4;

extern "C" void* FUN_001b41e4(Unk1B41E4* self, s32 index) {
    if (self->count <= index) {
        return NULL;
    }
    return self->items[index];
}
