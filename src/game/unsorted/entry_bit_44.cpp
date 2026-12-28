/* FUN_0015acb8 (0x15ACB8): bit 2 of the flags of entry index of the class at vtable 0x63C7E4 (0x13429C and 0x143EF4
 * call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063c7e4.h"

extern "C" u32 FUN_0015acb8(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_14_2;
}
