/* armcc 5.04 b82 matched TU. */
/* Draws of actors with no file here yet: each draws its model with a copy of the actor's matrix. "Actor N's" is the
 * draw slot of the profile with that id. Written from the game's code. */
#include "global.h"

extern "C" {

// 0x2BEDC8: in a table of functions at 0x68C5CC.
struct Unk2BEDC8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x11C];
    /* 0x314 */ void* model;
};

void FUN_002bedc8(Actor* thisx, PlayState* play) {
    Unk2BEDC8* self = (Unk2BEDC8*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x39FECC: the draw slot of actor 0xAB's profile.
struct Unk39FECC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
};

void FUN_0039fecc(Actor* thisx, PlayState* play) {
    Unk39FECC* self = (Unk39FECC*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x408460: actor 0x1BB's.
struct Unk408460 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x20];
    /* 0x218 */ void* model;
};

void FUN_00408460(Actor* thisx, PlayState* play) {
    Unk408460* self = (Unk408460*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x409634: actor 0x7D's.
struct Unk409634 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
};

void FUN_00409634(Actor* thisx, PlayState* play) {
    Unk409634* self = (Unk409634*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x40B79C: actor 0x17D's.
struct Unk40B79C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model;
};

void FUN_0040b79c(Actor* thisx, PlayState* play) {
    Unk40B79C* self = (Unk40B79C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x431B94: set by 0x25F048.
struct Unk431B94 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1C];
    /* 0x214 */ void* model;
};

void FUN_00431b94(Actor* thisx, PlayState* play) {
    Unk431B94* self = (Unk431B94*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x44DD2C: actor 0x226's.
struct Unk44DD2C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ void* model;
};

void FUN_0044dd2c(Actor* thisx, PlayState* play) {
    Unk44DD2C* self = (Unk44DD2C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x483494: actor 0x110's.
struct Unk483494 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ void* model;
};

void FUN_00483494(Actor* thisx, PlayState* play) {
    Unk483494* self = (Unk483494*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4956F4: actor 0x143's.
struct Unk4956F4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x28];
    /* 0x220 */ void* model;
};

void FUN_004956f4(Actor* thisx, PlayState* play) {
    Unk4956F4* self = (Unk4956F4*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4A4B80: actor 0x20B's.
struct Unk4A4B80 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ void* model;
};

void FUN_004a4b80(Actor* thisx, PlayState* play) {
    Unk4A4B80* self = (Unk4A4B80*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4BED5C: actor 0x216's.
struct Unk4BED5C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ void* model;
};

void FUN_004bed5c(Actor* thisx, PlayState* play) {
    Unk4BED5C* self = (Unk4BED5C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4BEDA0: actor 0x251's; always has a model.
struct Unk4BEDA0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* model;
};

void FUN_004beda0(Actor* thisx, PlayState* play) {
    Unk4BEDA0* self = (Unk4BEDA0*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_001fe898(self->model, &mtx);
    FUN_0020a898(self->model, 1);
}

// 0x4BF8C0: actor 0x153's.
struct Unk4BF8C0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ void* model;
};

void FUN_004bf8c0(Actor* thisx, PlayState* play) {
    Unk4BF8C0* self = (Unk4BF8C0*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4E112C: actor 0x21D's.
struct Unk4E112C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x24];
    /* 0x21C */ void* model;
};

void FUN_004e112c(Actor* thisx, PlayState* play) {
    Unk4E112C* self = (Unk4E112C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4E146C: set by 0x4B36C0.
struct Unk4E146C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2C];
    /* 0x224 */ void* model;
};

void FUN_004e146c(Actor* thisx, PlayState* play) {
    Unk4E146C* self = (Unk4E146C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4E547C: set by 0x408D18 and 0x5776D8.
struct Unk4E547C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1C];
    /* 0x214 */ void* model;
};

void FUN_004e547c(Actor* thisx, PlayState* play) {
    Unk4E547C* self = (Unk4E547C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4E62C8: actor 0x1B0's.
struct Unk4E62C8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ void* model;
};

void FUN_004e62c8(Actor* thisx, PlayState* play) {
    Unk4E62C8* self = (Unk4E62C8*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4EC7EC: actor 0x173's.
struct Unk4EC7EC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x18];
    /* 0x210 */ void* model;
};

void FUN_004ec7ec(Actor* thisx, PlayState* play) {
    Unk4EC7EC* self = (Unk4EC7EC*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4EC82C: set by 0x437C38.
struct Unk4EC82C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x64];
    /* 0x25C */ void* model;
};

void FUN_004ec82c(Actor* thisx, PlayState* play) {
    Unk4EC82C* self = (Unk4EC82C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x507DD4: actor 0x14C's.
struct Unk507DD4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA4];
    /* 0x29C */ void* model;
};

void FUN_00507dd4(Actor* thisx, PlayState* play) {
    Unk507DD4* self = (Unk507DD4*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// 0x4E141C: set by 0x415AA0 and 0x4B36C0. Also hands the actor's unk_17C to the model's material.
struct Unk4E141C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x28];
    /* 0x220 */ void* model;
};

void FUN_004e141c(Actor* thisx, PlayState* play) {
    Unk4E141C* self = (Unk4E141C*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_005e80a4(FUN_001f26c8(self->model), self->actor.unk_17C);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
