/* armcc 5.04 b82 matched TU. */
/* FUN_001b8f74 (0x1B8F74): makes an object (vtable 0x63D8EC) of kind 4 and type 2 with an id, in memory it gets from
 * its owner. Written from the game's code. */
#include "global.h"
#include <new>

struct Unk1B8F74Owner {
    virtual void* Alloc(u32 size) = 0;
};

struct Unk1B8F74Base {
    Unk1B8F74Base(void* owner, u32 id) : owner(owner), id(id), unk_14(-1) {
    }
    virtual ~Unk1B8F74Base();

    /* 0x04 */ s32 kind;
    /* 0x08 */ s32 type;
    /* 0x0C */ void* owner;
    /* 0x10 */ u32 id;
    /* 0x14 */ s32 unk_14;
};

struct Unk1B8F74 : Unk1B8F74Base {
    Unk1B8F74(void* owner, u32 id) : Unk1B8F74Base(owner, id) {
        kind = 4;
        type = 2;
    }
    virtual ~Unk1B8F74();

    /* 0x18 */ char unk_18[0x4];
}; // size = 0x1C

extern "C" {

Unk1B8F74* FUN_001b8f74(Unk1B8F74Owner* self, u32 id) {
    return new (self->Alloc(sizeof(Unk1B8F74))) Unk1B8F74(self, id);
}
}
