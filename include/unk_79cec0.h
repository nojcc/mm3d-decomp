// The element class of the array at 0x79CEC0 (0x204 bytes each, destroyed by FUN_00241c94 through FUN_00100394): a list
// of draw commands and the description it is made from. No assert string names the file and no zeldaret counterpart, so
// the names are placeholders.
#ifndef MM3D_UNK_79CEC0_H
#define MM3D_UNK_79CEC0_H

#include "global.h"

// One of the description's six 8-byte entries, which FUN_005e1a20 fills.
typedef struct Unk79CEC0Entry {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ s16 unk_2;
    /* 0x4 */ f32 unk_4;
} Unk79CEC0Entry; // size = 0x8

// The description, as far as its setters write it. FUN_005e17f8 fills it with defaults.
typedef struct Unk79CEC0Desc {
    void SetFlag(u32 flag, s32 on) {
        if (on) {
            flags |= flag;
        } else {
            flags &= ~flag;
        }
    }
    /* 0x000 */ const void* entries;
    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ s32 entryCount;
    /* 0x010 */ const u16* indices;
    /* 0x014 */ s32 indexCount;
    /* 0x018 */ char unk_018[0x4];
    /* 0x01C */ u32 flags;
    /* 0x020 */ char unk_020[0xFC];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ char unk_120[0x14];
    /* 0x134 */ s16 unk_134;
    /* 0x136 */ s16 unk_136;
    /* 0x138 */ u8 unk_138;
    /* 0x139 */ char unk_139[0x3];
    /* 0x13C */ u16 unk_13C;
    /* 0x13E */ char unk_13E[0x2];
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144;
    /* 0x145 */ u8 unk_145;
    /* 0x146 */ u8 unk_146;
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ Unk79CEC0Entry unk_148[6];
    /* 0x178 */ char unk_178[0x14];
    /* 0x18C */ void* unk_18C[16];
} Unk79CEC0Desc; // size = 0x1CC

class Unk79CEC0 {
  public:
    Unk79CEC0();                          // 0x1407C0
    Unk79CEC0(const Unk79CEC0Desc* desc); // 0x20AE8C
    ~Unk79CEC0();                         // 0x1C4514
    void FUN_001c449c();

    /* 0x000 */ Unk79CEC0Desc* unk_000; // the description in use: its own copy
    /* 0x004 */ Unk79CEC0Desc unk_004;
    /* 0x1D0 */ char unk_1D0[0x10];
    /* 0x1E0 */ u32 unk_1E0[4]; // FUN_001f1e90 stores one by its index
    /* 0x1F0 */ void* unk_1F0;
    /* 0x1F4 */ void* unk_1F4;
    /* 0x1F8 */ void* unk_1F8;
    /* 0x1FC */ void* unk_1FC;
    /* 0x200 */ char unk_200[0x4];
}; // size = 0x204

extern "C" {
void FUN_001f1e90(Unk79CEC0* self, s32 index, u32 value);       // 0x1F1E90
void FUN_003002fc(Unk79CEC0Desc* self);                         // 0x3002FC: clears it
void FUN_005e1a14(Unk79CEC0Desc* self, s32 index, void* value); // 0x5E1A14
void FUN_005e1ad8(Unk79CEC0Desc* self, u16 value);              // 0x5E1AD8
}

#endif
