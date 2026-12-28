/* armcc 5.04 b82 matched TU. */
/* FUN_001454b8 (0x1454B8): destroys its parts and clears itself. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063d224.h"

extern "C" {

void FUN_001454b8(Unk63D224* self) {
    if (self->pool.buffer != NULL) {
        s32 i;

        for (i = 0; i < self->pool.count; i++) {
            self->pool.list[i]->~UnkMessageElement();
        }
        memset(self->pool.buffer, 0, self->pool.size);
        self->pool.used = 0;
        self->pool.count = 0;
    }
    FUN_0014554c(&self->table);
    self->pool.buffer = NULL;
    self->pool.size = 0;
    self->pool.used = 0;
    self->pool.list = NULL;
    self->pool.count = 0;
    self->values = NULL;
    self->id = -1;
    self->language = -1;
    self->unk_45 = 0;
    self->unk_44 = 0;
}
}
