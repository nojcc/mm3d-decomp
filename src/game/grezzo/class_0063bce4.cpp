/* armcc 5.04 b82 matched TU. */
/* Grezzo's model class at vtable 0x63BCE4 (include/grezzo/class_0063bce4.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063bce4.h"

void Unk63BCE4::vfunc_0C() {
    FUN_005eac24(this, 0);
}

void Unk63BCE4::FUN_005e95b8(s32 index) {
    if (index < jointCount) {
        jointShown[index] = true;
    }
}

void Unk63BCE4::FUN_005e9c60(s32 index) {
    if (index < jointCount) {
        jointShown[index] = false;
    }
}

void Unk63BCE4::vfunc_40(u8 arg) {
    unk_19 = arg;
}

void Unk63BCE4::vfunc_2C() {
    unk_164 = false;
    res->unk_6F = false;
}

#ifdef NON_MATCHING
// 0x5EAD98, slot 17. Two words longer: after each matrix copy armcc loads the callee's first argument into r2 and
// moves it to r0, where the game moves the copy's result to r1 and loads r0 directly. Writing the copy as a copy
// constructor, the callee as a member, or the matrix as a by-value argument changes nothing.
void Unk63BCE4::vfunc_44() {
    Unk63BCE4Mtx mtx;

    if (!unk_164) {
        FUN_005e8000(res, FUN_00140960(&mtx, &unk_14->mtx));
        if (unk_1A) {
            FUN_005e95d4(this);
        }
        FUN_005edc08(unk_08, FUN_00140960(&mtx, &unk_14->mtx));
        unk_164 = true;
    }
}
#endif

void Unk63BCE4::vfunc_4C() {
    if (res->GetUnk05()) {
        FUN_005e6948(unk_14, res->GetUnk68());
    }
}

// Slot 18, one shape with its material's index. FUN_005e67dc follows it, so armlink's --branchnop makes the last branch
// a NOP.
void Unk63BCE4::vfunc_48(Unk63BBB4Shape* shape, s32 index) {
    FUN_0016756c(unk_14, shape->data->unk_002 && res->GetUnk05());
    FUN_00140e10((Unk140E10*)unk_14, &unk_154[index]);
    vfunc_5C(shape, index);
    FUN_005e9c7c(this, shape, index);

    Unk5E6C30* state = &unk_24[index];

    FUN_005e6c30(state, res);

    Unk63BCE4Material* material = &unk_0C->list->materials[index];

    FUN_005e6ee4(state, res, material);
    FUN_005e6648(unk_14, state);
    FUN_005e67dc(unk_14, state);
}
