/* armcc 5.04 b82 matched TU. */
/* Grezzo's model class at vtable 0x63BBB4 (include/grezzo/class_0063bbb4.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063bbb4.h"

void Unk63BBB4::vfunc_0C() {
    FUN_005e4f24(this, 0);
}

void Unk63BBB4::vfunc_40(u8 arg) {
    unk_19 = arg;
}

void Unk63BBB4::vfunc_2C() {
    unk_160 = false;
}

void Unk63BBB4::FUN_005e3a9c(s32 index) {
    if (index < jointCount) {
        jointShown[index] = true;
    }
}

void Unk63BBB4::FUN_005e4084(s32 index) {
    if (index < jointCount) {
        jointShown[index] = false;
    }
}

void Unk63BBB4::vfunc_34(void* arg) {
    unk_08 = arg;
}

void Unk63BBB4::vfunc_3C(void* arg) {
    unk_14 = arg;
}

void Unk63BBB4::vfunc_28(Unk63BBB4Resource* res) {
    if (this->res != NULL) {
        this->res->useCount--;
    }
    this->res = res;
    if (res != NULL) {
        res->useCount++;
    }
}

void Unk63BBB4::vfunc_38(void* arg) {
    unk_0C = arg;
}

void Unk63BBB4::vfunc_58() {
    if (res->GetUnk05()) {
        FUN_005e6948(unk_14, res->GetUnk68());
        FUN_005e6600(unk_14);
    }
}

void Unk63BBB4::vfunc_64(Unk63BBB4Shape* shape) {
    flags &= ~0xC;
    flags |= ((shape->data->count > 1 && shape->data->type == 1) || shape->data->type == 2) ? 4 : 0;
    flags |= (shape->data->type == 2) ? 8 : 0;
    FUN_00157328(unk_14, flags);
}
