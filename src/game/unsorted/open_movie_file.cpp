/* armcc 5.04 b82 matched TU. */
/* FUN_0013470c (0x13470C): opens the movie's file and keeps who to tell. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c7e4.h"

extern "C" {

void FUN_0013470c(Unk63C7D4* self, u32 a, u32 b, Unk63C7E4* arg, u32 c) {
    struct MoviePlayer* m = (struct MoviePlayer*)FUN_00158ae0();
    void* n = FUN_00158ae0();

    if (self->state != 0) {
        FUN_001594a4(n);
        self->unk_08 = -1;
        self->unk_0C = -1;
        self->state = 0;
        self->unk_10 = NULL;
    }
    if (FUN_00144454(m, a, b, c)) {
        self->unk_10 = arg;
        self->state = 1;
    }
}
}
