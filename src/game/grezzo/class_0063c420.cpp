/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63C420 (include/grezzo/class_0063c420.h): slot 8, and FUN_005f78b4
 * (0x5F78B4), which its slot 4 calls; slot 1 of its listener (0x61473C); and
 * FUN_00611230 (0x611230). The last two are in one file: slot 1 keeps the object in r3 over the call (0x614788 to
 * 0x614798), which the compiler does only for a function it has compiled in the same file. Slot 1 reads the held button
 * before it tests arg3 (0x614770). Slot 0 is not defined here, so this file does not emit the vtable. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063c420.h"
#include "grezzo/class_0063a9f4.h"
#include "unk_10fe30.h"

void Unk63C420::vfunc_20() {
    s32 i;

    for (i = 0; i < 14; i++) {
        entries[i].layout = 0;
        entries[i].unk_04 = 0;
        entries[i].unk_08 = 0;
        entries[i].unk_0C = 0;
        entries[i].unk_10 = 0;
        entries[i].unk_14 = 0;
        entries[i].unk_18 = 0.0f;
        entries[i].unk_1C = 0.0f;
        entries[i].unk_20 = 0.0f;
        entries[i].unk_24 = 0;
        entries[i].unk_28 = 0;
    }
    unk_41C = 0;
    unk_420 = 0;
    unk_424 = 0;
    unk_428 = 0;
    unk_42C = 0;
    unk_430 = 0;
    unk_178 = 0;
    unk_179 = 0;
    owner = NULL;
    unk_438 = 0;
    unk_43C = 0;
}

// The place of a button's song in the table: the first two share one.
static inline u16 SlotOf(u8 index) {
    s32 slot = 0;

    if (index > 1) {
        slot = index - 1;
    }
    return slot;
}

bool FUN_005f78b4(Unk63C420* self, bool pressed, bool held, bool arg3, f32 step, f32 x, f32 y) {
    struct Unk63C7E4* table = FUN_00169074();
    bool result = arg3;

    for (s32 i = 0; i < 14; i++) {
        if (self->entries[i].layout == NULL) {
            continue;
        }

        u8 index = i;
        s32 count = 0;

        if (i < 13) {
            count = FUN_001463ac(table, SlotOf(index));
        }
        if (i == 13 || count >= 1) {
            if (FUN_001463ac(FUN_00169074(), 11) > 0 && index == 0) {
                continue;
            }
            if (FUN_001463ac(FUN_00169074(), 11) <= 0 && index == 1) {
                continue;
            }
            if (FUN_001463ac(FUN_00169074(), 11) <= 0 && index == 12) {
                continue;
            }
            result &= self->entries[i].layout->vfunc_14(step, x, y, pressed, held, arg3, NULL, true);
        } else if (pressed && self->entries[i].unk_14 != NULL && FUN_0060ad44(self->entries[i].unk_14, 0, x, y)) {
            u8 start = index;

            if (start <= 1) {
                start = 0;
            }
            FUN_005f6c9c(self, start, true);
        }
    }
    return result;
}

extern "C" s32 FUN_00611230(Unk63C420* self, UiStateLayout* button) {
    s32 i;

    for (i = 0; i < 14; i++) {
        if (self->entries[i].layout == button) {
            return i;
        }
    }
    return 13;
}

bool Unk63C420::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    if (!IsPadIdle(&owner->state) || unk_179) {
        return false;
    }
    // Read before arg3 is tested (0x614770).
    UiStateLayout* held = GetHeldButton();
    if (arg3 && held == button && owner != NULL) {
        FUN_005f7478(this, FUN_00611230(this, button), true);
        return true;
    }
    return false;
}
