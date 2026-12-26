/* armcc 5.04 b82 matched TU. */
/* FUN_001cc0f0 (0x1CC0F0): opens a sequence file: keeps it, its data and its labels when its header is one it can read.
 * Written from the game's code. */
#include "sound/sequence_file.h"

extern "C" {

static inline bool IsReadable(const Unk1CC0F0File* f, u32 magic) {
    if (f->magic != magic) {
        return false;
    }
    if (f->version < 0x01000000 || f->version > 0x01010000) {
        return false;
    }
    return true;
}

Unk1CC0F0* FUN_001cc0f0(Unk1CC0F0* self, const Unk1CC0F0File* file) {
    self->file = NULL;
    self->data = NULL;
    self->labels = NULL;
    if (!IsReadable(file, 0x51455343)) {
        return self;
    }
    self->file = file;
    self->data = FUN_001d1e4c(file) + 8;
    self->labels = FUN_001d1eb8(self->file) + 8;
    return self;
}
}
