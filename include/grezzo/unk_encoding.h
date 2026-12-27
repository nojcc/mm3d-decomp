// The base of six text encodings whose vtables are at 0x63CFC4, 0x63CFD8, 0x63D0C0, 0x63D624, 0x63D878 and
// 0x63D88C: each has Decode in slot 0, this class's Count (0x613804) in slot 1 and Encode in slot 2. The game has
// no vtable of its own for it, so Decode and Encode are declared plain virtual (not pure) and never defined: Decode
// is then its key function and no file emits its vtable. No assert string names it, so the name is a placeholder.
#ifndef MM3D_UNK_ENCODING_H
#define MM3D_UNK_ENCODING_H

#include "global.h"

struct UnkEncoding {
    // The code point at src, or 0 when it is NULL or too short or the unit is malformed; *outLen (when not NULL)
    // gets the bytes it took, 0 on failure.
    virtual u32 Decode(const void* src, u32 size, u32* outLen); // [0]
    // How many code points Decode reads from src before it returns 0.
    virtual u32 Count(const void* src, u32 size); // [1] 0x613804
    // Writes c to dst and returns the bytes written, or 0 when dst is NULL or too short or c can't be written.
    virtual u32 Encode(void* dst, u32 size, u32 c); // [2]
}; // size = 0x4

// Encoded text and its encoding.
struct UnkEncodedString {
    UnkEncodedString();                                                  // 0x1B8B28: clears its three words
    UnkEncodedString(const u16* str);                                    // 0x17EED8: str in the encoding at 0x656738
    UnkEncodedString(UnkEncoding* encoding, const void* data, u32 size); // no copy in the game (symbols/removed.csv)

    /* 0x0 */ UnkEncoding* encoding;
    /* 0x4 */ const void* data;
    /* 0x8 */ u32 size;
}; // size = 0xC

// The code points in str, or 0 when it has no data or no encoding.
u32 FUN_00613968(const UnkEncodedString* str); // 0x613968

extern "C" UnkEncoding D_00656738; // 0x00656738

#endif
