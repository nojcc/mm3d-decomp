/* armcc 5.04 b82 matched TU. */
/* FUN_0060ede8 (0x60EDE8): which entry has this name, or -1. Written from the game's code. */
#include "global.h"

struct Unk60EDE8Item {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual const char* Name();
    char x[160];
};
struct Unk60EDE8 {
    u16 count;
    Unk60EDE8Item* items;
};

extern "C" {

s32 FUN_0060ede8(Unk60EDE8* self, const char* name) {
    for (s32 i = 0; i < self->count; i++) {
        if (FUN_006104a4(self->items[i].Name(), name)) {
            return i;
        }
    }
    return -1;
}
}
