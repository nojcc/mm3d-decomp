/* RVCT 4.1 b1049 matched TU. */
/* FUN_001556b0 (0x1556B0): reads the part of the file that the header's entry of type 0x2001 names into the buffer,
 * when it fits, and gives it to FUN_001667e4. A failed seek or read keeps the file's result in unk_180. Written from
 * the game's code: no zeldaret counterpart.
 * FUN_00155758 (0x155758): the same for the entry of type 0x2000, which goes to FUN_001667f0; an offset of -1 means
 * there is no such part. */
#include "global.h"
#include "unk_165890.h"

extern "C" {

bool FUN_001556b0(Unk1556B0* self, void* buffer, u32 bufferSize) {
    s32 offset = FUN_0016a348(&self->unk_13C.unk_00);
    u32 size = FUN_0015a94c(&self->unk_13C.unk_00);

    if (size > bufferSize) {
        return false;
    }

    if (!FUN_001658f4(&self->unk_11C, offset, 0)) {
        self->unk_180 = self->unk_11C.unk_18;
        return false;
    }

    u32 readSize = 0;

    if (!FUN_00165890(&self->unk_11C, buffer, size, &readSize)) {
        self->unk_180 = self->unk_11C.unk_18;
        return false;
    }

    if (readSize != size) {
        return false;
    }

    FUN_001667e4(&self->unk_13C, buffer);
    return true;
}

bool FUN_00155758(Unk1556B0* self, void* buffer, u32 bufferSize) {
    s32 offset = FUN_0016a3c0(&self->unk_13C.unk_00);
    u32 size = FUN_0016a388(&self->unk_13C.unk_00);

    if (offset == -1 || size > bufferSize) {
        return false;
    }

    if (!FUN_001658f4(&self->unk_11C, offset, 0)) {
        self->unk_180 = self->unk_11C.unk_18;
        return false;
    }

    u32 readSize = 0;

    if (!FUN_00165890(&self->unk_11C, buffer, size, &readSize)) {
        self->unk_180 = self->unk_11C.unk_18;
        return false;
    }

    if (readSize != size) {
        return false;
    }

    FUN_001667f0(&self->unk_13C, buffer);
    return true;
}
}
