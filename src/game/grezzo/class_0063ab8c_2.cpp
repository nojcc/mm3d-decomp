/* armcc 5.04 b82 NON_MATCHING. */
/* Unk63AB8CEntry::FUN_005c3890 (0x5C3890): fills an entry and makes its array of Unk63AC40. Written from the game's
 * code. Its floats are passed as words: the caller stores them on the stack (0x6169E4). */
#include "grezzo/class_0063ab8c.h"
#include "source_locations.h"
#include <new>

#ifdef NON_MATCHING
// 7 words off: the order of a store and of the size's multiplication (0x5C38D8 to 0x5C38F4).
__softfp void Unk63AB8CEntry::FUN_005c3890(u16 arg1, u16 arg2, void* arg3, f32 arg4, u16 arg5, s32 count, f32 arg7,
                                           void* heap, f32 arg9) {
    FUN_00150298();
    this->heap = heap;
    unk_04 = arg1;
    unk_06 = arg2;
    unk_08 = arg3;
    unk_0C = arg4;
    unk_10 = arg5;
    this->count = count;
    unk_18 = arg7;
    unk_20 = arg9;
    items = (Unk63AC40*)FUN_001df978(heap, count * sizeof(Unk63AC40), LOC_LayoutClass_cpp_84);
    for (s32 i = 0; i < count; i++) {
        new (&items[i]) Unk63AC40;
    }
}
#endif
