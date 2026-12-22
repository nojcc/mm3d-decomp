/* armcc 5.04 b82 matched TU. */
/* FUN_004659ec (0x4659EC): sets the actor's matrix on the models at +0x218 and +0x21C, then draws both. FUN_004b29d0
 * (0x4B29D0): draws the models at +0x20C and +0x210 with the actor's matrix. Written from the game's code. */
#include "global.h"

typedef struct Unk4659EC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x20];
    /* 0x218 */ void* modelA;
    /* 0x21C */ void* modelB;
} Unk4659EC;

typedef struct Unk4B29D0 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ void* modelA;
    /* 0x210 */ void* modelB;
} Unk4B29D0;

extern "C" {

void FUN_004659ec(Unk4659EC* self, PlayState* play) {
    FUN_001fe898(self->modelA, &self->actor.modelMtx);
    FUN_001fe898(self->modelB, &self->actor.modelMtx);
    FUN_0020a898(self->modelA, 0);
    FUN_0020a898(self->modelB, 0);
}

void FUN_004b29d0(Unk4B29D0* self, PlayState* play) {
    FUN_001fe898(self->modelA, &self->actor.modelMtx);
    FUN_0020a898(self->modelA, 0);
    FUN_001fe898(self->modelB, &self->actor.modelMtx);
    FUN_0020a898(self->modelB, 0);
}
}
