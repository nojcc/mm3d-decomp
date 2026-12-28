/* armcc 5.04 b82 matched TU. */
/* FUN_004d5b68 (0x4D5B68): draws the glow at the object's place, then its model. Written from the game's code.
 * FUN_00333130 (0x333130): the same for another actor, which first sets the model's alpha from its own. */
#include "global.h"

typedef struct Unk4D5B68 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x74];
    /* 0x26C */ Model* model;
} Unk4D5B68;

typedef struct Unk4D5B68Player {
    /* 0x000 */ char unk_000[0x17C];
    /* 0x17C */ void* unk_17C;
} Unk4D5B68Player;

typedef struct Unk333130 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x24];
    /* 0x21C */ u8 alpha;
    /* 0x21D */ char unk_21D[0xFB];
    /* 0x318 */ Model* model;
} Unk333130;

extern "C" {

void FUN_004d5b68(Actor* thisx, PlayState* play) {
    Unk4D5B68* self = (Unk4D5B68*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00333130(Actor* thisx, PlayState* play) {
    Unk333130* self = (Unk333130*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);
    FUN_0020eac4(self->model, 4, 2, 0.0f, 0.0f, 0.0f, self->alpha / 255.0f);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
