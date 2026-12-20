/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63ACDC (include/grezzo/class_0063acdc.h): slots 3 and 9 (NON_MATCHING), which seek the file and
 * give its size, passing a failure to FUN_00192e1c with the pc (armcc's __current_pc), and slot 10, which reads
 * through it. The file's Read (0x13C184) is the next function, so the tail call is armlink's --branchnop NOP. The
 * destructor is not defined here, so this file does not emit the vtable. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063acdc.h"

s32 Unk63ACDC::vfunc_28(s32* bytesRead, void* buffer, u32 size) {
    return file.Read(bytesRead, buffer, size);
}

#ifdef NON_MATCHING
// Both 2 words off: the game takes the pc and then tests bit 31 with lsrs into a scratch register; armcc tests it with
// tst before it takes the pc (and with cmp #0 when written result < 0 or result >> 31).
void Unk63ACDC::vfunc_0C(s64 offset, s32 base) {
    Unk63ACDC_FatalIfFailed(file.Seek(offset, base), __current_pc());
}

s64 Unk63ACDC::vfunc_24() {
    s64 size;

    Unk63ACDC_FatalIfFailed(file.GetSize(&size), __current_pc());
    return size;
}
#endif
