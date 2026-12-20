/* armcc 5.04 b82 matched TU. */
/* The factory at vtable 0x63B964 (include/grezzo/class_0063b964.h): slot 2. Slot 0 is not defined here, so this file
 * does not emit the vtable. The placement new is guarded with a null test of the memory, as the game does. No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b964.h"
#include <new>

void* Unk63B964::vfunc_08(void* mem, void* arg1, s32 arg2, s32 arg3, void* arg4, s32 arg5) {
    return new (mem) Unk63B890(arg1, arg2, arg3, arg4, arg5);
}
