// A file stream as far as FUN_001556b0 and FUN_00155758 read it, and the object they load from it. No assert string
// names either.
#ifndef MM3D_UNK_165890_H
#define MM3D_UNK_165890_H

#include "types.h"
#include "grezzo/result.h"
#include "unk_16a348.h"

#ifdef __cplusplus
typedef struct Unk165890 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ Result unk_18; // the last file operation's result
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ char unk_1D[0x3];
} Unk165890; // size = 0x20

struct Unk1556B0 {
    /* 0x000 */ char unk_000[0x11C];
    /* 0x11C */ Unk165890 unk_11C;
    /* 0x13C */ Unk1667E4 unk_13C;
    /* 0x180 */ Result unk_180; // unk_11C.unk_18 when a seek or read failed
};

extern "C" {
bool FUN_001658f4(Unk165890* file, s32 offset, s32 whence);             // 0x1658F4: seeks
bool FUN_00165890(Unk165890* file, void* dst, u32 size, u32* readSize); // 0x165890: reads
bool FUN_001556b0(Unk1556B0* self, void* buffer, u32 bufferSize);       // 0x1556B0
bool FUN_00155758(Unk1556B0* self, void* buffer, u32 bufferSize);       // 0x155758
}
#endif

#endif
