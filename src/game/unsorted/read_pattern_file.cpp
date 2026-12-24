/* armcc 5.04 b82 matched TU. */
/* FUN_001cc160 (0x1CC160): reads a pattern's file, if it is one this code can read. Written from the game's code. */
#include "global.h"

struct Unk1CC160F {
    u32 magic;
    u32 b;
    u32 version;
};
struct Unk1CC160B {
    u32 magic;
    u32 size;
};
struct Unk1CC160 {
    const Unk1CC160F* file;
    const Unk1CC160B* info;
    const Unk1CC160B* data;
};

extern "C" {

void FUN_001cc160(Unk1CC160* self, const Unk1CC160F* file) {
    if (file->magic != 0x50545343) {
        return;
    }
    if (file->version < 0x10000 || file->version > 0x10100) {
        return;
    }
    self->file = file;
    const Unk1CC160B* info = (const Unk1CC160B*)FUN_001d1f20(file);

    if (info->magic != 0x4F464E49) {
        return;
    }
    const Unk1CC160B* data = (const Unk1CC160B*)FUN_001d1f8c(self->file);

    if (data->magic != 0x54414450) {
        return;
    }
    self->info = info + 1;
    self->data = data + 1;
}
}
