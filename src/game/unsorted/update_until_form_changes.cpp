/* armcc 5.04 b82 matched TU. */
/* FUN_004ac5c8 (0x4AC5C8): updates its animation, and once the player's form is not its own clears the save's first
 * byte, stops drawing and updates with FUN_001f17d0. FUN_004c2804 (0x4C2804): updates its animation, and once the
 * player's form is not its own clears the save's first byte, stops drawing and updates with FUN_001f17d0. Written
 * from the game's code. */
#include "global.h"

class Unk4AC5C8Anim {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1C() = 0;
    virtual void v20(PlayState* play) = 0; // +0x20
};

typedef struct Unk4AC5C8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x7];
    /* 0x1FF */ u8 unk_1FF;
    /* 0x200 */ char unk_200[0x134];
    /* 0x334 */ char anim[0x4];
} Unk4AC5C8;

extern "C" {

void FUN_004ac5c8(PlayState* play, Unk4AC5C8* self) {
    ((Unk4AC5C8Anim*)self->anim)->v20(play);
    if (self->unk_1FF != gCommonData.save.playerForm) {
        gCommonData.save.unk_0000 = 0;
        self->actor.update = FUN_001f17d0;
        self->actor.draw = NULL;
    }
}

void FUN_004c2804(PlayState* play, Unk4AC5C8* self) {
    ((Unk4AC5C8Anim*)self->anim)->v20(play);
    if (self->unk_1FF != gCommonData.save.playerForm) {
        gCommonData.save.unk_0000 = 0;
        self->actor.update = FUN_001f17d0;
        self->actor.draw = NULL;
    }
}
}
