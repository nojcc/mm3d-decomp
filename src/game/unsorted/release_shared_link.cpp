/* armcc 5.04 b82 matched TU. */
/* FUN_001c7338 (0x1C7338): destroys what it holds when it is the last link to it, else unlinks itself from the others;
 * returns itself. Written from the game's code. */
#include "global.h"

class Unk1C7338Obj {
  public:
    virtual void v0() = 0;
    virtual void v4(void* arg) = 0;
};

typedef struct Unk1C7338 {
    /* 0x0 */ Unk1C7338Obj* allocator;
    /* 0x4 */ Unk1C7338Obj* object;
    /* 0x8 */ struct Unk1C7338* next;
    /* 0xC */ struct Unk1C7338* prev;
} Unk1C7338;

extern "C" {

Unk1C7338* FUN_001c7338(Unk1C7338* self) {
    if (self->next == NULL || self->next == self) {
        if (self->object != NULL) {
            self->object->v0();
            self->allocator->v4(self->object);
        }
    } else {
        self->next->prev = self->prev;
        self->prev->next = self->next;
        self->next = NULL;
        self->prev = NULL;
    }
    self->object = NULL;
    return self;
}
}
