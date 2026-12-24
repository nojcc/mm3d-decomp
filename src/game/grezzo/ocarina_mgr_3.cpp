/* armcc 5.04 b82 matched TU. */
/* OcarinaMgr::FUN_005a030c (0x5A030C, include/z3Docarina.h): clears the ocarina's state and its flags. Written from the
 * game's code. */
#include "global.h"

void OcarinaMgr::FUN_005a030c(void) {
    unk_10 = 0;
    unk_14 = 0;
    unk_48 = 0xFFFF;
    unk_4C = 0;
    FUN_0012b8c8(this, 1);
    unk_23 = 0;
    unk_2C = 0;
    unk_87 = 0;
    ocarinaFlags = 0;
    unk_10 = 0;
    FUN_001ca37c(this);
    unk_48 = unk_10;
}
