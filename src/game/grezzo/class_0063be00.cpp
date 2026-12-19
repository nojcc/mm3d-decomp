/* armcc 5.04 b82 matched TU. */
/* Grezzo's model class at vtable 0x63BE00 (include/grezzo/class_0063be00.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063be00.h"

void Unk63BE00::vfunc_50() {
    if (!unk_160) {
        unk_160 = true;
    }
    unk_18C = false;
}

void Unk63BE00::vfunc_64(Unk63BBB4Shape* shape) {
    flags &= ~0xC;
    flags |= ((shape->data->count > 1 && shape->data->type == 1) || shape->data->type == 2) ? 4 : 0;
    flags |= (shape->data->type == 2) ? 8 : 0;
    FUN_00157328(unk_14, flags);
}
