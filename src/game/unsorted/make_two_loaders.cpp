/* armcc 5.04 b82 matched TU. */
/* FUN_0014ed64 (0x14ED64): makes the two loaders and gives them their files. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0014ed64(struct PlayState* play) {
    struct Unk168600* p = (struct Unk168600*)FUN_001df978(D_0072F7F0, 64, D_00644348);

    D_0066AB3C.unk_4 = p != NULL ? FUN_00168600(p) : p;
    FUN_001682a8(D_0066AB3C.unk_4, play);
    FUN_00168400(D_0066AB3C.unk_4, 37);
    FUN_00168400(D_0066AB3C.unk_4, 38);
    struct Unk168050* q = (struct Unk168050*)FUN_001df978(D_0072F7F0, 28, D_006442EC);

    D_0066AB3C.unk_8 = q != NULL ? (struct Unk168050*)FUN_00168284((struct Unk168284*)q) : q;
    FUN_00168050(D_0066AB3C.unk_8, play);
}
}
