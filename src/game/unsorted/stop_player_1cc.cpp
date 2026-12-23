/* armcc 5.04 b82 matched TU. */
/* FUN_005f6238 (0x5F6238): stops the player at +0x1CC and passes it to FUN_0019294c. Written from the game's code. */
#include "grezzo/class_0063c814.h"

typedef struct Unk5F6238 {
    /* 0x000 */ char unk_0[0x1CC];
    /* 0x1CC */ void* player;
} Unk5F6238;

extern "C" {

void FUN_005f6238(Unk5F6238* self) {
    UiAnimPlayer_Play(self->player, NULL, 0, 0.0f);
    FUN_0019294c(self->player);
}
}
