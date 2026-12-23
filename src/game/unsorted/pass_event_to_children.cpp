/* armcc 5.04 b82 matched TU. */
/* FUN_005ef054 (0x5EF054): passes an event to its children, first to last or last to first. Written from the game's
 * code. */
#include "global.h"

class Unk5EF054Child {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void* arg);
};
struct Unk5EF054List {
    s32 count;
    Unk5EF054Child* children[1];
    Unk5EF054Child*& operator[](s32 i) {
        return children[i];
    }
    Unk5EF054Child** begin() {
        return children;
    }
    Unk5EF054Child** end() {
        return &children[count];
    }
};
struct Unk5EF054 {
    s32 unk_0;
    Unk5EF054List list;
};

extern "C" {

void FUN_005ef054(Unk5EF054* self, void* arg, s32 order) {
    switch (order) {
        case 0:
            for (Unk5EF054Child** it = self->list.begin(); it != self->list.end(); it++) {
                (*it)->v2(arg);
            }
            break;
        case 1:
            for (s32 i = self->list.count - 1; i >= 0; i--) {
                self->list[i]->v2(arg);
            }
            break;
    }
}
}
