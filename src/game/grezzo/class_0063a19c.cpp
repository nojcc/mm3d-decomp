/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A19C (include/grezzo/class_0063a19c.h). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a19c.h"

#ifdef NON_MATCHING
// Each is 2 words off (vfunc_14 8): the game loads ops and then obj with two LDRs, where armcc pairs the two
// neighbouring fields into one LDM or LDRD. A local for ops or an explicit dereference of the pointer gave the same.

void Unk63A19C::vfunc_08(s32 arg) {
    ops->unk_00(obj, arg);
}

void Unk63A19C::vfunc_14(s32 arg, s32* out) {
    *out = ops->unk_04(obj);
    ops->unk_08(obj, arg);
}

void Unk63A19C::vfunc_18(s32 arg) {
    ops->unk_0C(obj, arg);
}

void Unk63A19C::vfunc_20() {
    ops->unk_18(obj);
}

void Unk63A19C::vfunc_24() {
    ops->unk_14(obj);
}

void Unk63A19C::vfunc_28() {
    ops->unk_1C(obj);
}
#endif
