/* armcc 5.04 b82 matched TU. */
/* FUN_0023fe44 (0x23FE44): returns the player to standing, and keeps the angle. Written from the game's code. */
#include "global.h"

typedef struct Unk23FE44 {
    /* 0x00000 */ char unk_00000[0xC2];
    /* 0x000C2 */ s16 unk_000C2;
    /* 0x000C4 */ char unk_000C4[0x11D70];
    /* 0x11E34 */ s16 unk_11E34;
} Unk23FE44;

extern "C" {

void FUN_0023fe44(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_00203500, 1);
    FUN_00226e64(play, self, Player_GetIdleAnim(self), -6.0f);
    ((Unk23FE44*)self)->unk_11E34 = ((Unk23FE44*)self)->unk_000C2;
}
}
