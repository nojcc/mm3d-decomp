/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63ACDC (include/grezzo/class_0063acdc.h): slots 3 and 9, which seek the file and
 * give its size, passing a failure to FUN_00192e1c with the pc (armcc's __current_pc), and slot 10, which reads
 * through it. The file's Read (0x13C184) is the next function, so the tail call is armlink's --branchnop NOP. The
 * destructor is not defined here, so this file does not emit the vtable. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063acdc.h"
#include "grezzo/result.h"

s32 Unk63ACDC::vfunc_28(s32* bytesRead, void* buffer, u32 size) {
    return file.Read(bytesRead, buffer, size);
}

// The pc is taken before the failure is tested.
void Unk63ACDC::vfunc_0C(s64 offset, s32 base) {
    s32 result = file.Seek(offset, base);
    u32 pc = __current_pc();

    if (Result(result).IsFailure()) {
        FUN_00192e1c(result, pc);
    }
}

s64 Unk63ACDC::vfunc_24() {
    s64 size;
    s32 result = file.GetSize(&size);
    u32 pc = __current_pc();

    if (Result(result).IsFailure()) {
        FUN_00192e1c(result, pc);
    }
    return size;
}
