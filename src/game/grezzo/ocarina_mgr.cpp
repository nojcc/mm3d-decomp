/* armcc 5.04 b82 matched TU. */
/* The ocarina singleton's destructor (include/z3Docarina.h). No assert string names the file.
 * FUN_0012be68 clears unk_68 and passes the flags on to FUN_0012be74, the next function. */
#include "global.h"

OcarinaMgr::~OcarinaMgr() {
    unk_00.FUN_00155014();
}

void OcarinaMgr::FUN_0012be68(u32 ocarinaFlags) {
    unk_68 = 0;
    FUN_0012be74(ocarinaFlags);
}
