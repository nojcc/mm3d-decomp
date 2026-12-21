/* armcc 5.04 b82 matched TU. */
/* FUN_0016b5ac: under the lock at 0x7B377C, drops the oldest entry of a ring (head at +0x34 wraps at the capacity
 * at +0x8, count at +0x38) and returns whether there was one (callers 0x1446CC and 0x158D70). Written from the
 * game's code; no assert string names the file. FUN_0016b574, under the same lock, writes the count through an out
 * pointer and returns whether the ring exists. The head and count are volatile: the game reloads both after
 * each store. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

struct Unk16B5AC {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 capacity;
    /* 0x0C */ char unk_0C[0x28];
    /* 0x34 */ volatile s32 head;
    /* 0x38 */ volatile s32 count;
};

extern "C" {

extern OsCriticalSection D_007B377C;

s32 FUN_0016b574(Unk16B5AC* self, s32* count) {
    if (self == NULL) {
        return false;
    }
    FUN_00192be0(&D_007B377C);
    *count = self->count;
    FUN_00192c40(&D_007B377C);
    return true;
}

s32 FUN_0016b5ac(Unk16B5AC* self) {
    if (self == NULL) {
        return false;
    }
    FUN_00192be0(&D_007B377C);
    if (self->count == 0) {
        FUN_00192c40(&D_007B377C);
        return false;
    }
    self->head++;
    if (self->head == self->capacity) {
        self->head = 0;
    }
    self->count--;
    FUN_00192c40(&D_007B377C);
    return true;
}
}
