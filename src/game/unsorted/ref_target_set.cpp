/* armcc 5.04 b82 matched TU. */
/* FUN_00166d6c (0x166D6C): points the object at +0x58C at a new target, keeping the targets' reference counts (the
 * byte at +0x4F5) (callers 0x167030, 0x167120, 0x1FD604). Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk166D6CTarget {
    /* 0x000 */ char unk_000[0x4F5];
    /* 0x4F5 */ u8 refCount;
} Unk166D6CTarget;

typedef struct Unk166D6C {
    /* 0x000 */ char unk_000[0x58C];
    /* 0x58C */ Unk166D6CTarget* target;
} Unk166D6C;

extern "C" void FUN_00166d6c(Unk166D6C* self, Unk166D6CTarget* target) {
    if (self->target != NULL) {
        self->target->refCount--;
    }
    self->target = target;
    if (target != NULL) {
        target->refCount++;
    }
}
