/* armcc 5.04 b82 matched TU. */
/* FUN_0015631c (0x15631C): the value an id has in its table, or NULL. Written from the game's code. */
#include "global.h"

struct Unk15631CEntry {
    s32 id;
    void* value;
};
struct Unk15631C {
    s32 unk_0;
    s32 count;
    Unk15631CEntry entries[1];
};

extern "C" {

void* FUN_0015631c(Unk15631C* self, s32 id) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->entries[i].id == id) {
            return self->entries[i].value;
        }
    }
    return NULL;
}
}
