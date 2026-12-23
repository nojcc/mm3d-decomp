/* armcc 5.04 b82 matched TU. */
/* FUN_004aef90 (0x4AEF90): picks a random offset and starts moving with animation 48. Written from the game's code. */
#include "global.h"

typedef void (*Unk4AEF90ActionFunc)(struct Unk4AEF90* self, PlayState* play);

typedef struct Unk4AEF90 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x340];
    /* 0x5C4 */ u8 unk_5C4;
    /* 0x5C5 */ char unk_5C5[0x1];
    /* 0x5C6 */ s16 unk_5C6;
    /* 0x5C8 */ s16 unk_5C8;
    /* 0x5CA */ char unk_5CA[0x2];
    /* 0x5CC */ s16 unk_5CC;
    /* 0x5CE */ char unk_5CE[0x2];
    /* 0x5D0 */ s16 unk_5D0;
    /* 0x5D2 */ s16 unk_5D2;
    /* 0x5D4 */ s16 unk_5D4;
    /* 0x5D6 */ s16 unk_5D6;
    /* 0x5D8 */ f32 unk_5D8;
    /* 0x5DC */ f32 unk_5DC;
    /* 0x5E0 */ char unk_5E0[0xC];
    /* 0x5EC */ Vec3f unk_5EC;
    /* 0x5F8 */ Vec3f unk_5F8;
    /* 0x604 */ char unk_604[0xB0];
    /* 0x6B4 */ Unk4AEF90ActionFunc actionFunc;
} Unk4AEF90;

extern "C" {

void FUN_004aef90(Unk4AEF90* self) {
    FUN_00512ba4(&self->skelAnime, 48);
    self->unk_5D2 = 0;
    self->actor.speed = 5.0f;
    self->unk_5D8 = 7.8f;
    self->unk_5DC = 0.5f;
    self->unk_5D4 = 0x2000;
    self->unk_5D6 = 5;
    self->unk_5F8.x = Rand_CenteredFloat(200.0f);
    self->unk_5F8.y = Rand_CenteredFloat(80.0f);
    self->unk_5F8.z = Rand_CenteredFloat(200.0f);
    Math_Vec3f_Copy(&self->unk_5EC, &self->actor.world.pos);
    self->unk_5CC = 0;
    self->unk_5C6 = 75;
    self->unk_5C8 = 0;
    self->unk_5D0 = 300;
    self->unk_5D8 += FUN_001e8770() * 3.0f;
    self->unk_5C4 = 0;
    self->actionFunc = FUN_003e973c;
}
}
