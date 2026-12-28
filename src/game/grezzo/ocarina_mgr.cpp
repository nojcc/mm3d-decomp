/* armcc 5.04 b82 matched TU. */
/* The ocarina singleton's destructor (include/z3Docarina.h). No assert string names the file.
 * FUN_0012be68 has the body of mm's AudioOcarina_StartDefault (zeldaret/mm, https://github.com/zeldaret/mm, CC0-1.0,
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c): it clears unk_68 (mm's D_801D8530) and
 * passes the flags on to FUN_0012be74, the next function; FUN_004e52e4 calls it on the singleton. */
#include "global.h"

OcarinaMgr::~OcarinaMgr() {
    unk_00.FUN_00155014();
}

void OcarinaMgr::FUN_0012be68(u32 ocarinaFlags) {
    unk_68 = false;
    FUN_0012be74(ocarinaFlags);
}
