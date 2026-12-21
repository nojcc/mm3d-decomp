/* FUN_005e5b08 (0x5E5B08): clears the byte at +0xB of the object at Unk63C030's +0x94 and the byte at +0x6F of what
 * that object points to at +0x58C (include/grezzo/class_0063c030.h). Its callers are Unk63BC9C::vfunc_2C (0x5E8B7C)
 * and Unk63C030's slot 11 (0x5EEA5C), both on unk_94. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063c030.h"

extern "C" void FUN_005e5b08(Unk63C030Child* self) {
    self->unk_00B = false;
    self->unk_58C->unk_6F = false;
}
