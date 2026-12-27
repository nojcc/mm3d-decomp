/* armcc 5.04 b82. FUN_005ef054 is NON_MATCHING: see the comment on it. */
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
};
struct Unk5EF054 {
    s32 unk_0;
    Unk5EF054List list;
};

extern "C" {

#ifdef NON_MATCHING
// About 3 words off. It matches with the list read through three getters that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void FUN_005ef054(Unk5EF054* self, void* arg, s32 order) {
    switch (order) {
        case 0:
            for (Unk5EF054Child** it = self->list.children; it != &self->list.children[self->list.count]; it++) {
                (*it)->v2(arg);
            }
            break;
        case 1:
            for (s32 i = self->list.count - 1; i >= 0; i--) {
                self->list.children[i]->v2(arg);
            }
            break;
    }
}
#endif
}
