/* armcc 5.04 b82 matched TU. */
/* FUN_0061a290 (0x61A290): constructs D_006B0918, a holder of a pointer, around D_006B091C. The game runs it among the
 * static initialisers, so it is written as the placement new of an object whose constructor stores the pointer. Written
 * from the game's code. */
#include "global.h"
#include <new>

struct Unk006B0918 {
    Unk006B0918(u32* p) : unk_0(p) {
    }

    /* 0x0 */ u32* unk_0;
};

extern "C" {

extern u32 D_006B091C;
extern Unk006B0918 D_006B0918;

void FUN_0061a290(void) {
    new (&D_006B0918) Unk006B0918(&D_006B091C);
}
}
