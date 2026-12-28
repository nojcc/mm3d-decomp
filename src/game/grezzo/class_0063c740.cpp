/* armcc 5.04 b82 matched TU. */
/* FUN_005fbe84 (0x5FBE84): the constructor of the class at vtable 0x63C740 (include/grezzo/class_0063c740.h). The
 * destructor is not defined here, so this file does not emit the vtable. FUN_005fb564 (0x5FB564): the address of
 * unk_518. Written from the game's code. */
#include "grezzo/class_0063c740.h"

Unk63C740::Unk63C740() {
}

extern "C" {

Unk1F202C* FUN_005fb564(Unk63C740* self) {
    return &self->unk_518;
}
}
