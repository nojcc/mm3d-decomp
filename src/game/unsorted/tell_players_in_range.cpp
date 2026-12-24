/* armcc 5.04 b82 matched TU. */
/* FUN_001b4170 (0x1B4170): passes two values to FUN_0017d170 for each player from the range's high four bits to its low
 * four. Written from the game's code. */
#include "global.h"
#include "unk_weak_ref.h"

typedef struct Unk1B4170 {
    /* 0x00 */ void* players[16];
    /* 0x40 */ u8 on;
    /* 0x41 */ char unk_41[0x8];
    /* 0x49 */ u8 unk_49;
} Unk1B4170;

extern "C" {

static inline void Tell(UnkWeakRef* r, s32 a, s32 b) {
    if (r->obj != NULL) {
        FUN_0017d170(r->obj, a, b);
    }
}
void FUN_001b4170(Unk1B4170* self, u8 range, s32 a, s32 b) {
    if (self->on == 0 && self->unk_49 == 0) {
        return;
    }
    s32 first = range >> 4;
    s32 last = range & 0xF;

    if (first == 0) {
        first = last;
    }
    for (s32 i = first; i <= last; i++) {
        UnkWeakRef ref(&self->players[i]);

        Tell(&ref, a, b);
    }
}
}
