/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00166da0 (0x166DA0), of the class at vtable 0x63BC4C: records two lists of commands once, and then patches a
 * value in the second. Written from the game's code. */
#include "grezzo/class_0063bc4c.h"

extern "C" {

#ifdef NON_MATCHING
// About 37 words off: the game keeps the buffer's address in a register (0x166DC8), gives it to FUN_00140e54 too
// (0x166DFC), and has the patch after the second list (0x166F50).
void FUN_00166da0(Unk63BC4C* self) {
    static u32 DAT_007bbf44[0x1000]; // where both lists are recorded before they are stored

    if (self->unk_006) {
        if (!self->unk_004) {
            FUN_00132c2c(&self->unk_010, DAT_007bbf44, sizeof(DAT_007bbf44));
            FUN_00141b24(self->unk_590, &self->unk_010);
            FUN_00132408(self);
            FUN_00140d84(self->unk_590);
            FUN_00140e54(self->unk_590);
            if (self->unk_020.capacity != 0) {
                FUN_00132b34(&self->unk_020, DAT_007bbf44, FUN_00146354(&self->unk_010));
            } else {
                FUN_00132a68(&self->unk_020, DAT_007bbf44, FUN_00146354(&self->unk_010), 0x1C0, false);
            }
            self->unk_004 = true;
        }

        if (self->unk_005) {
            if (self->unk_007) {
                if ((self->unk_058 != 0) && !((*self->unk_584)->unk_1C & 0x100)) {
                    Unk132CB0 finder;

                    FUN_00132cb0(&finder);
                    finder.list = &self->unk_03C;
                    FUN_00132c84(&finder, self->unk_588->unk_244, self->unk_058);
                }
                self->unk_007 = (u8)(self->unk_007 + 1) % 3;
            }
        } else {
            if (!((*self->unk_584)->unk_1C & 0x100)) {
                if (!self->unk_00A) {
                    FUN_001320c4(self);
                }
                FUN_00132c2c(&self->unk_010, DAT_007bbf44, sizeof(DAT_007bbf44));
                FUN_00141b24(self->unk_590, &self->unk_010);
                FUN_00132380(self);
                FUN_00140d84(self->unk_590);
                FUN_00140e54(self->unk_590);
                if (self->unk_03C.capacity != 0) {
                    FUN_00132b34(&self->unk_03C, DAT_007bbf44, FUN_00146354(&self->unk_010));
                } else {
                    FUN_00132a68(&self->unk_03C, DAT_007bbf44, FUN_00146354(&self->unk_010), 0x160, true);
                }
            }
            self->unk_005 = true;
            self->unk_007 = 0;
        }
    }
}
#endif
}
