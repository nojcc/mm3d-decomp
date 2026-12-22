/* armcc 5.04 b82 matched TU. */
/* FUN_0060cc98 (0x60CC98): whether the header its second argument points to starts with 'CSTM' and its word at +8 is
 * from 0x2000000 to 0x2020000. Written from the game's code. */
#include "global.h"

typedef struct Unk60CC98 {
    /* 0x0 */ u32 magic;
    /* 0x4 */ char unk_4[0x4];
    /* 0x8 */ u32 version;
} Unk60CC98;

extern "C" {

s32 FUN_0060cc98(void* arg0, Unk60CC98* header) {
    s32 ok;

    if (header->magic != 0x4D545343) {
        return 0;
    }
    ok = 0;
    if (header->version - 0x2000000 <= 0x20000) {
        ok = 1;
    }
    return ok;
}
}
