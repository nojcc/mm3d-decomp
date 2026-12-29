// The class whose vtable address point is 0x63BA7C (header at 0x63BA74): the 0x4C-byte node z_room.cpp's
// FUN_004dd538 allocates for a room's model (docs/joker_anchors.md); ZARInfo_GetCMBByIndex and 0x59771C build one
// too. Slot 0 (0x5E1B04) instantiates the CMB model it is given. No assert string names the class.
#ifndef MM3D_CLASS_0063BA7C_H
#define MM3D_CLASS_0063BA7C_H

#include "global.h"

// A growable list of 12-byte items; 0x137CF8 pushes one, allocating through FUN_001ccdb4's allocator.
struct Unk137CF8 {
    /* 0x00 */ char unk_00[0x20];
};

// What FUN_00156568 pushes onto Unk1D6F7C's list: a kind and the pointer to release.
struct Unk156568Node {
    /* 0x0 */ s32 kind;
    /* 0x4 */ void* ptr;
};

// The frame's two command lists; FUN_00131970 swaps them.
struct Unk131970 {
    /* 0x00 */ s32 current;
    /* 0x04 */ u32 lists[2];
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ u32 longest;
}; // size = 0x18

// Two display buffers of one format, size and place, which of them is current, and the buffer a screen capture copies
// from. Unk1D6F7C has three, at +0x24, +0x50 and +0x7C.
struct Unk1254B0 {
    /* 0x00 */ u8 initialized;
    /* 0x01 */ s8 index;
    /* 0x04 */ u32 names[2];
    /* 0x0C */ u32 addresses[2];
    /* 0x14 */ u32 format;
    /* 0x18 */ s32 width;
    /* 0x1C */ s32 height;
    /* 0x20 */ u32 location;
    /* 0x24 */ char unk_24[0x4];
    /* 0x28 */ struct Unk1361BC* source; // the buffer whose attachments are copied
}; // size = 0x2C

// What D_006A3A48.unk_04 points to (FUN_001d6f7c returns it), as far as matched code reads it.
struct Unk1D6F7C {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(void* p); // FUN_001159dc calls it
    virtual void vfunc_0C();        // Graph_FrameEnd calls the four
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();

    /* 0x004 */ u8 unk_004; // Graph_FrameEnd does nothing while it is 0
    /* 0x005 */ u8 unk_005; // the frames until the screens are lit
    /* 0x006 */ char unk_006[0x1E];
    /* 0x024 */ Unk1254B0 targets[3];     // FUN_00115a30 copies unk_A8 to them
    /* 0x0A8 */ struct Unk1361BC* unk_A8; // whose color attachment the screen captures copy
    /* 0x0AC */ Unk131970 unk_AC;
    /* 0x0C4 */ char unk_0C4[0x1];
    /* 0x0C5 */ u8 unk_C5; // the captures halve the size and skip 0x1E00 when set
    /* 0x0C6 */ char unk_0C6[0x2];
    /* 0x0C8 */ s32 unk_0C8; // unk_0CC's limit
    /* 0x0CC */ s32 unk_0CC;
    /* 0x0D0 */ s32 unk_0D0; // the count Graph_FrameEnd waits for
    /* 0x0D4 */ OsCriticalSection unk_D4;
    /* 0x0E0 */ OsLightEvent unk_E0;
    /* 0x0E8 */ char unk_0E8[0x8];
    /* 0x0F0 */ Unk137CF8 list;    // FUN_00156568 pushes onto it
    /* 0x110 */ Unk137CF8 unk_110; // FUN_001251b0 pushes onto it
    /* 0x130 */ Unk137CF8 unk_130; // FUN_00131d00 pushes onto it
    /* 0x150 */ Unk137CF8 unk_150; // FUN_00140bc4 pushes onto it
    /* 0x170 */ char unk_170[0x20];
    /* 0x190 */ u32 unk_190; // copied into each new Unk63BA7C's unk_30
};

extern "C" {
void FUN_00137cf8(Unk137CF8* list, Unk156568Node** node);           // 0x137CF8: pushes *node
void FUN_00156568(Unk1D6F7C* self, void* ptr);                      // 0x156568
void FUN_001251b0(Unk1D6F7C* self, void* ptr);                      // 0x1251B0: the same for the list at +0x110
void FUN_00131d00(Unk1D6F7C* self, void* ptr);                      // 0x131D00: the same for the list at +0x130
void FUN_00140bc4(Unk1D6F7C* self, void* ptr);                      // 0x140BC4: the same for the list at +0x150
void FUN_00131968(Unk1D6F7C* self);                                 // 0x131968: ends the frame's command list
void FUN_00131d44(Unk1D6F7C* self);                                 // 0x131D44
void Graph_RunBoundCmdlist(Unk131970* self);                        // 0x140B10
void Graph_FrameEnd(Unk1D6F7C* self, u32 screens, s32 wait);        // 0x124EC0
void FUN_00131970(Unk131970* self);                                 // 0x131970
void FUN_001254b0(Unk1254B0* self, u32 flags, s32 a, s32 b, s32 c); // 0x1254B0
void FUN_00115a30(Unk1D6F7C* self, u32 mask);                       // 0x115A30
void FUN_00115d58(Unk1254B0* self, u32 format, s32 width, s32 height, u32 location); // 0x115D58
}

struct Unk63BA7C;

// The head of a CMB's skeleton chunk, as far as 0x5E22FC and EnPart_Init read it.
struct Unk5E22FCChunk {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 boneCount;
};

// What slot 0 makes for a skeleton: the chunk, its bones and the node.
struct Unk63BA7CSkeleton {
    /* 0x00 */ Unk5E22FCChunk* chunk;
    /* 0x04 */ void* bones;
    /* 0x08 */ Unk63BA7C* node;
}; // size = 0xC

struct Unk63BA7C {
    Unk63BA7C();                      // 0x140650
    virtual void vfunc_00(void* cmb); // [0] 0x5E1B04

    /* 0x04 */ void* unk_04; // the CMB file slot 0 (0x5E1B04) is given
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ Unk63BA7CSkeleton* unk_24; // slot 0 builds it when the CMB has a skeleton (0x5E2330)
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D; // 1 from the constructor
    /* 0x2E */ u8 unk_2E;
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ u32 unk_34;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u32 unk_3C;
    /* 0x40 */ u32 unk_40;
    /* 0x44 */ u32 unk_44;
    /* 0x48 */ u32 unk_48;
}; // size = 0x4C

#endif
