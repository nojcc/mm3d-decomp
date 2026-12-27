/* armcc 5.04 b82. FUN_0019a180 is NON_MATCHING: see the comment on it. */
/* FUN_0019a180 (0x19A180): destroys what it holds, unlinks it from its list and passes it on to its owner. Written from
 * the game's code. */
#include "global.h"

class Unk19A180Obj {
  public:
    virtual void v0() = 0;
    virtual void v4(void* arg) = 0;
};

typedef struct Unk19A180Link {
    /* 0x0 */ Unk19A180Obj* allocator;
    /* 0x4 */ Unk19A180Obj* object;
    /* 0x8 */ struct Unk19A180Link* next;
    /* 0xC */ struct Unk19A180Link* prev;

    void Release() {
        if (next == NULL || next == this) {
            if (object != NULL) {
                object->v0();
                allocator->v4(object);
            }
        } else {
            next->prev = prev;
            prev->next = next;
            next = NULL;
            prev = NULL;
        }
        object = NULL;
    }
} Unk19A180Link;

typedef struct Unk19A180Item {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk19A180Link link;
} Unk19A180Item;

typedef struct Unk19A180 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Unk19A180Obj* owner;
} Unk19A180;

extern "C" {
#ifdef NON_MATCHING
// 9 words off. It matches with the two calls in helpers that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_0019a180(Unk19A180* self, Unk19A180Item* item) {
    item->link.Release();
    self->owner->v4(item);
}
#endif
}
