// The object 0x5D20CC and FUN_001272d4 hold at +4: FUN_0060b690 looks an entry up in it, by asking the object at +8
// first, while that is on. Its class is not known.
#ifndef MM3D_UNK_60B690_H
#define MM3D_UNK_60B690_H

#include "global.h"

struct Unk60B690Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual const char* v3(u32 id);

    /* 0x4 */ u8 unk_04; // whether it is on
};

struct Unk60B690 {
    const char* Ask(u32 id) {
        if (unk_08 != NULL && unk_08->unk_04) {
            return unk_08->v3(id);
        }
        return NULL;
    }

    /* 0x0 */ void* unk_00;
    /* 0x4 */ struct Unk1BD798* unk_04; // what FUN_0060ce0c looks in
    /* 0x8 */ Unk60B690Obj* unk_08;
};

extern "C" {
u32 FUN_0015a78c(Unk60B690* self);                 // 0x15A78C: whether unk_04 is set
const char* FUN_0060b690(Unk60B690* self, u32 id); // 0x60B690: the name of an id, or NULL
}

#endif
