/* FUN_00146360 (0x146360): the byte at +8 of an object whose class has no header, read inside its critical section
 * at +0x17C (0x134788 calls it). The enter and leave calls are written out: the game computes the section's address
 * for each. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

typedef struct Unk146360 {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ u8 unk_008;
    /* 0x009 */ char unk_009[0x173];
    /* 0x17C */ OsCriticalSection lock;
} Unk146360;

extern "C" u8 FUN_00146360(Unk146360* self) {
    u8 value;

    FUN_00192be0(&self->lock);
    value = self->unk_008;
    FUN_00192c40(&self->lock);
    return value;
}
