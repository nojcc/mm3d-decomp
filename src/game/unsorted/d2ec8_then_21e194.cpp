/* armcc 5.04 b82 matched TU. */
/* FUN_003c2f8c (0x3C2F8C): calls FUN_001d2ec8 with its arguments, FUN_003ef3a8 and 0, then FUN_0021e194 with them and
 * 155. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003ef3a8(void); // 0x3EF3A8

void FUN_003c2f8c(PlayState* play, Player* self) {
    FUN_001d2ec8(play, self, (void*)FUN_003ef3a8, 0);
    FUN_0021e194(play, self, 155);
}
}
