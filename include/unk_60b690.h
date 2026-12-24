// The object 0x5D20CC and FUN_001272d4 hold at +4: FUN_0060b690 looks an entry up in it, by asking the object at +8
// first, while that is on. Its class is not known.
#ifndef MM3D_UNK_60B690_H
#define MM3D_UNK_60B690_H

#include "global.h"

struct Unk60B690Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* v3(s32 arg);

    /* 0x4 */ u8 unk_04; // whether it is on
};

struct Unk60B690 {
    void* Ask(s32 arg) {
        if (unk_08 != NULL && unk_08->unk_04) {
            return unk_08->v3(arg);
        }
        return NULL;
    }

    /* 0x0 */ void* unk_00;
    /* 0x4 */ void* unk_04; // what FUN_0060ce0c looks in
    /* 0x8 */ Unk60B690Obj* unk_08;
};

extern "C" {
u32 FUN_0015a78c(Unk60B690* self);            // 0x15A78C: whether unk_04 is set
void* FUN_0060b690(Unk60B690* self, s32 arg); // 0x60B690
}

#endif
