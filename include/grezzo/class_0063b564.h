// The class whose vtable address point is 0x63B564 (header at 0x63B55C); the code at 0x1B5D64 refers to it. Slot 4
// stores a flag and passes it to the node at 0x9C, as FUN_005d7a0c passes one along a list of the same nodes. No
// assert string names it.
#ifndef MM3D_CLASS_0063B564_H
#define MM3D_CLASS_0063B564_H

#include "global.h"
#include "grezzo/link_list.h"

// What the list at Unk1B5C30's +0x1DC holds. The name is a placeholder.
struct Unk1D0F1C {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ LinkNode node;
}; // size = 0xC

// The object FUN_001b5c30 returns, as far as the C reads it.
struct Unk1B5C30 {
    /* 0x000 */ char unk_000[0x1C4];
    /* 0x1C4 */ OsCriticalSection lock; // FUN_00155d7c initialises it
    /* 0x1D0 */ char unk_1D0[0xC];
    /* 0x1DC */ LinkList unk_1DC; // FUN_001b4e08 adds to it and FUN_001d0f1c removes
};

extern "C" {
// Sets the byte at 0x17 to the flag and, on a change, bit 1 of the halfword at 0x20; unread.
void FUN_005d62c4(void* obj, s8 flag); // 0x5D62C4
// Returns a function-local static object (guarded); unread.
Unk1B5C30* FUN_001b5c30(); // 0x1B5C30
// Unlinks the entry from the list at +0x1DC.
void FUN_001d0f1c(Unk1B5C30* self, Unk1D0F1C* entry); // 0x1D0F1C
}

// A node of the lists FUN_005d7a0c walks (next at 0x1AC); slot 4 of 0x63B564 sets one.
struct Unk63B564Node {
    bool IsOn() {
        return on;
    }
    void SetFlag(bool flag) {
        if (enabled && IsOn() != flag) {
            on = flag;
            FUN_005d62c4(unk_1A8, flag);
        }
    }

    /* 0x000 */ char unk_000[0x134];
    /* 0x134 */ u8 on;
    /* 0x135 */ u8 enabled;
    /* 0x136 */ char unk_136[0x72];
    /* 0x1A8 */ void* unk_1A8;
    /* 0x1AC */ Unk63B564Node* next;
};

// The base class whose vtable address point is 0x63B5C4; its slot 0 initialises it, and 0x63B564's slot 0 calls that
// first.
struct Unk63B5C4 {
    void FUN_005d8d3c(); // [0] 0x5D8D3C

    /* 0x00 */ void* vtable;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ bool flag;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 unk_40;
};

struct Unk63B564 : Unk63B5C4 {
    void FUN_005d84f4();          // [0] 0x5D84F4
    void FUN_005d8910();          // [3] 0x5D8910
    void FUN_005d8950(bool flag); // [4] 0x5D8950

    /* 0x44 */ char unk_44[0xC];
    /* 0x50 */ Unk1D0F1C unk_50;
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 unk_5D;
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ s8 unk_5F;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ char unk_70[0x8];
    /* 0x78 */ char unk_78[0x10];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ char unk_8C[0x5];
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93;
    /* 0x94 */ u8 unk_94;
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ char unk_96[0x6];
    /* 0x9C */ Unk63B564Node* node;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ u8 unk_A1;
    /* 0xA2 */ u8 unk_A2;
};

#endif
