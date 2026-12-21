/* armcc 5.04 b82 matched TU. */
/* FUN_001674a0 (0x1674A0): copies size bytes from src to a writer's cursor (+0x8) and advances it, doing nothing for
 * a size of 0 (callers 0x157384, 0x15766C, 0x157860). Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1674A0 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8* cursor;
} Unk1674A0;

extern "C" void FUN_001674a0(Unk1674A0* self, const void* src, u32 size) {
    if (size != 0) {
        memcpy(self->cursor, src, size);
        self->cursor += size;
    }
}
