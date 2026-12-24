/* armcc 5.04 b82 matched TU. */
/* FUN_0060b690 (0x60B690): asks the object at +8 first, while it is on, and then FUN_0060ce0c. Written from the
 * game's code. */
#include "global.h"

struct Unk60B690Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* v3(s32 arg);
    u8 unk_04;
};
struct Unk60B690 {
    void* unk_00;
    void* unk_04;
    Unk60B690Obj* unk_08;
    void* Ask(s32 arg) {
        if (unk_08 != NULL && unk_08->unk_04) {
            return unk_08->v3(arg);
        }
        return NULL;
    }
};

extern "C" {

void* FUN_0060b690(Unk60B690* self, s32 arg) {
    void* ret = self->Ask(arg);

    if (ret == NULL) {
        ret = FUN_0060ce0c(self->unk_04, arg);
    }
    return ret;
}
}
