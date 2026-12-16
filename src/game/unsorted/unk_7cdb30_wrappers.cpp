/* armcc 5.04 b82 matched TU. */
/* A call through the singleton at 0x7CDB30 (include/unk_7cdb30.h). No assert string names the file. */
#include "global.h"
#include "unk_7cdb30.h"

extern "C" {

void FUN_00188294(s32 arg) {
    Unk7CDB30::Get().FUN_00179cbc(arg);
}
}
