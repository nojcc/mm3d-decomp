/* armcc 5.04 b82 matched TU. */
/* Unk155188's constructor (0x155188): clears a voice's settings. Written from the game's code. */
#include "global.h"
#include "unk_165438.h"

Unk155188::Unk155188() {
    unk_0 = 0;
    unk_1 = 0;
    unk_2 = 0;
    unk_3 = 0;
    unk_4 = 127;
    unk_7 = 64;
    unk_8 = 0;
    unk_9 = 0;
    unk_A = 0;
    memset(unk_B, -1, 2);
    *(u16*)unk_5 = 0;
}
