/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D8D4 (include/grezzo/class_0063d8d4.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d8d4.h"

#ifdef NON_MATCHING
// The same difference as Unk63D8B0_Parse (0x60962C): the game keeps the size whole and tests size - 1 and size - 2.
s32 Unk63D8D4::Parse(const u8* data, u32 size) {
    s32 n = Unk63D940::Parse(data, size);

    if (n < 0) {
        return -1;
    }
    data += n;
    size -= n;
    if (size == 0) {
        return -1;
    }
    unk_18 = *data++;
    size--;
    if (size < 10) {
        return -1;
    }
    unk_1A = (data[0] << 8) | data[1];
    unk_1C = (data[2] << 8) | data[3];
    unk_1E = (data[4] << 8) | data[5];
    unk_20 = (data[6] << 8) | data[7];
    unk_22 = data[8];
    unk_23 = data[9];
    return n + 11;
}
#endif

bool Unk63D8D4::Equals(const Unk63D940* other) {
    const Unk63D8D4* o = (const Unk63D8D4*)other;

    return Unk63D940::Equals(other) && o->unk_18 == unk_18 && o->unk_1A == unk_1A && o->unk_1C == unk_1C &&
           o->unk_1E == unk_1E && o->unk_20 == unk_20 && o->unk_22 == unk_22 && o->unk_23 == unk_23;
}

void Unk63D8D4::Copy(const Unk63D940* other) {
    const Unk63D8D4* o = (const Unk63D8D4*)other;

    unk_1A = o->unk_1A;
    unk_1C = o->unk_1C;
    unk_1E = o->unk_1E;
    unk_20 = o->unk_20;
    unk_22 = o->unk_22;
    unk_23 = o->unk_23;
    unk_18 = o->unk_18;
    Unk63D940::Copy(other);
}
