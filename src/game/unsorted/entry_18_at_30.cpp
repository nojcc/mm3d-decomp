/* armcc 5.04 b82 matched TU. */
/* FUN_0015abf8 (0x15ABF8): the word at +0xC of entry N of the class at vtable 0x63C7E4. FUN_0015ac08 (0x15AC08): the
 * word at +0x4 of entry N. FUN_0015ac90 (0x15AC90): the halfword at +0x2 of entry N. FUN_00146470 (0x146470): bit 0
 * of the flags of entry N. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c7e4.h"

extern "C" {

u32 FUN_0015abf8(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_0C;
}

u32 FUN_0015ac08(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_04;
}

u16 FUN_0015ac90(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_02;
}

u32 FUN_00146470(Unk63C7E4* self, s32 index) {
    return self->entries[index].unk_14_0;
}
}
