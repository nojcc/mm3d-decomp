/* armcc 5.04 b82 matched TU. */
/* FUN_00126c04 (0x126C04): rounds the used size at +8 up to its alignment, clears the bytes added in the buffer at +4,
 * and stores the new size. Written from the game's code. */
#include "global.h"

typedef struct Unk126C04 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8* buffer;
    /* 0x8 */ u32 used;
} Unk126C04;

extern "C" {

void FUN_00126c04(Unk126C04* self, u32 align) {
    u32 end = (self->used + align - 1) & ~(align - 1);

    memset(self->buffer + self->used, 0, end - self->used);
    self->used = end;
}
}
