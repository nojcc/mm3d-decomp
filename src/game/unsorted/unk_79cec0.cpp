/* armcc 5.04 b82 matched TU. */
/* The element class of the array at 0x79CEC0 (0x204 bytes each; FUN_00241c94 destroys them through FUN_00100394 with
 * 0x1C4514). No assert string names the file and no zeldaret counterpart, so the names are placeholders. Unk727970's
 * constructor (0x161068) and destructor (0x161118) call the two on its list, which is what tells them apart: the
 * constructor (0x1407C0) clears the object, and the destructor (0x1C4514) clears its fields, then calls the release
 * (0x1C449C), which frees the two resources at +0x1F8 and +0x1FC. */
#include "unk_79cec0.h"

Unk79CEC0::Unk79CEC0() {
    unk_000 = NULL;
    unk_1F0 = NULL;
    unk_1F4 = NULL;
    unk_1F8 = NULL;
    unk_1FC = NULL;
    unk_1E0[0] = 0;
    unk_1E0[1] = 0;
    unk_1E0[2] = 0;
    unk_1E0[3] = 0;
    memset(&unk_004, 0, sizeof(unk_004));
}

Unk79CEC0::~Unk79CEC0() {
    unk_000 = NULL;
    unk_1E0[0] = 0;
    unk_1E0[1] = 0;
    unk_1E0[2] = 0;
    unk_1E0[3] = 0;
    FUN_001c449c();
}
