/* armcc 5.04 b82 matched TU. */
/* FUN_005d4034 (0x5D4034): copies the block into the heap it names and keeps its description. Written from the
 * game's code. */
#include "global.h"

struct Unk5D4034Heap {
    virtual void* vfunc_00();
    virtual void vfunc_04();
    virtual void* vfunc_08(u32 size);
};
struct Unk5D4034Info {
    u32 a, b;
    Unk5D4034Heap* heap;
    void* data;
    u32 size;
};
struct Unk5D4034X {
    char x[0x1C];
    Unk5D4034Info info;
    void Set(const Unk5D4034Info* i) {
        void* data = i->heap->vfunc_08(i->size);
        if (data != NULL) {
            memcpy(data, i->data, i->size);
            info = *i;
            info.data = data;
        }
    }
};

extern "C" {

void FUN_005d4034(Unk5D4034X* self, const Unk5D4034Info* info) {
    self->Set(info);
}
}
