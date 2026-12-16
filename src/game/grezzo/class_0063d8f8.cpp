/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D8F8 (include/grezzo/class_0063d8f8.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d8f8.h"

#ifdef NON_MATCHING
// 1 word off: the game tests the size left after the first byte with `subs r2, r2, #1`, armcc with `cmp r2, #1`.
s32 Unk63D8F8::Parse(const u8* data, u32 size) {
    s32 n = Unk63D940::Parse(data, size);

    if (n < 0) {
        return -1;
    }
    data += n;
    size -= n;
    if (size == 0) {
        return -1;
    }
    unk_18 = *data;
    return n + 1;
}
#endif

bool Unk63D8F8::Equals(const Unk63D940* other) {
    return Unk63D940::Equals(other) && ((const Unk63D8F8*)other)->unk_18 == unk_18;
}

void Unk63D8F8::Copy(const Unk63D940* other) {
    unk_18 = ((const Unk63D8F8*)other)->unk_18;
    Unk63D940::Copy(other);
}
