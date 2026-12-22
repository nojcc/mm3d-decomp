/* armcc 5.04 b82 matched TU. */
/* FUN_003481b0 (0x3481B0): plays the actor's animation 2, then 3 once that is over. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Ah/z_en_ah.h"

struct Unk3481B0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x710];
    /* 0x998 */ u16 unk_998;
    /* 0x99A */ char unk_99A[0x24];
    /* 0x9BE */ s16 unk_9BE;
}; // size = 0x9C0

extern "C" {

void FUN_003481b0(Unk3481B0* self, PlayState* play) {
    switch (self->unk_9BE) {
        case 0:
            FUN_0028f87c((EnAh*)self, 2);
            self->unk_9BE++;
            break;
        case 1:
            if (FUN_004cfac0(&self->skelAnime, self->skelAnime.endFrame, 1.0f / 1.5f)) {
                FUN_0028f87c((EnAh*)self, 3);
                self->unk_9BE++;
            }
            break;
    }
    self->unk_998 |= 9;
}
}
