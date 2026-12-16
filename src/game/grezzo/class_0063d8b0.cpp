/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D8B0 (include/grezzo/class_0063d8b0.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d8b0.h"

#ifdef NON_MATCHING
// 18 words off: the game keeps the size whole and tests size - 1 and size - 2, with the data pointer one and two bytes
// on; armcc steps the pointer and the size, or indexes the data. The big-endian read and the counts match.
s32 Unk63D8B0::Parse(const u8* data, u32 size) {
    s32 n = Unk63D940::Parse(data, size);
    u32 value;

    if (n < 0) {
        return -1;
    }
    if (size - n == 0) {
        return -1;
    }
    unk_18 = data[n];
    n++;
    if (size - n < 4) {
        return -1;
    }
    value = (data[n] << 24) | (data[n + 1] << 16) | (data[n + 2] << 8) | data[n + 3];
    unk_1C = (value >> 8) + 1;
    unk_20 = (value & 0xFF) + 1;
    return n + 4;
}
#endif

bool Unk63D8B0::Equals(const Unk63D940* other) {
    const Unk63D8B0* o = (const Unk63D8B0*)other;

    return Unk63D940::Equals(other) && o->unk_18 == unk_18 && o->unk_1C == unk_1C && o->unk_20 == unk_20;
}

void Unk63D8B0::Copy(const Unk63D940* other) {
    const Unk63D8B0* o = (const Unk63D8B0*)other;

    unk_1C = o->unk_1C;
    unk_20 = o->unk_20;
    unk_18 = o->unk_18;
    Unk63D940::Copy(other);
}
