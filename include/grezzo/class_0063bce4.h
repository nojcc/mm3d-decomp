// The class whose vtable address point is 0x63BCE4 (header at 0x63BCDC): a model with a shown flag per joint, like
// Unk63BBB4 but with the fields 4 bytes lower. No assert string names it. Slot 2 is 0 (--vfe).
#ifndef MM3D_CLASS_0063BCE4_H
#define MM3D_CLASS_0063BCE4_H

#include "global.h"
#include "grezzo/class_0063bbb4.h"
#include "grezzo/class_0063bc80.h"
#include "grezzo/gpu_command_buffer.h"

// What a Unk63BCE4 keeps for each of its materials: FUN_005e6c30 fills it from the resource.
// GetState is one instruction (bx lr), so armlink's --inline put a NOP at each call (symbols/removed.csv).
struct Unk5E6C30 {
    const Unk5E6C30* GetState() const;

    /* 0x000 */ u8 r;
    /* 0x001 */ u8 g;
    /* 0x002 */ u8 b;
    /* 0x003 */ char unk_003[0x161];
    /* 0x164 */ u8 unk_164[4]; // FUN_005e6ce8 sets one by its index
    /* 0x168 */ char unk_168[0xBC];
}; // size = 0x224

// A material of a model's file, as FUN_005e6ee4 is handed it.
struct Unk63BCE4Material {
    /* 0x000 */ char unk_000[0x180];
}; // size = 0x180

struct Unk63BCE4MaterialList {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk63BCE4Material materials[1]; // one per material
};

struct Unk63BCE4MaterialFile {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk63BCE4MaterialList* list;
};

// What slot 23 fills for a shape's material before FUN_001565e4 writes it as commands.
struct Unk1565E4 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x2];
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ char unk_04[0x1];
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ char unk_06[0x6];
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ char unk_10[0x6];
    /* 0x16 */ u16 unk_16;
}; // size = 0x18

struct Unk63BCE4 {
    virtual ~Unk63BCE4();                          // [0] 0x5EAE10, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08();                       // [2] 0
    virtual void vfunc_0C();                       // [3] 0x5EAC1C: FUN_005eac24(this, 0)
    virtual void vfunc_10();                       // [4] 0x5EAE08
    virtual void FUN_005e95b8(s32 index);          // sets jointShown[index] if index < jointCount; [5] 0x5E95B8
    virtual void FUN_005e9c60(s32 index);          // clears it; [6] 0x5E9C60
    virtual s8 FUN_00610860(s32 index);            // returns it, 0 past jointCount; [7] 0x610860
    virtual s32 FUN_00610858();                    // returns jointCount; [8] 0x610858
    virtual Unk63BBB4Resource* vfunc_24();         // [9] 0x610800, shared with Unk63BBB4: res
    virtual void vfunc_28(Unk63BBB4Resource* res); // [10] 0x5E5ACC, shared with Unk63BBB4
    virtual void vfunc_2C();                       // [11] 0x5E95A4
    virtual Unk63BCE4Owner* vfunc_30();            // [12] 0x610808: unk_04; slots 12 to 15 are Unk63BBB4's too
    virtual void vfunc_34(void* arg);              // [13] 0x5E5ABC: sets unk_08
    virtual void vfunc_38(void* arg);              // [14] 0x5E5B00: sets unk_0C
    virtual void vfunc_3C(void* arg);              // [15] 0x5E5AC4: sets unk_14
    virtual void vfunc_40(u8 arg);                 // [16] 0x5E94FC: stores arg at +0x19 (FUN_005ec12c)
    virtual void vfunc_44();                       // [17] 0x5EAD98
    virtual void vfunc_48(Unk63BBB4Shape* shape, s32 index); // [18] 0x5E6704
    virtual void vfunc_4C();                                 // [19] 0x5EAD60: Unk63BBB4's slot 22
    virtual void vfunc_50();                                 // [20] 0x5EA6EC
    virtual void vfunc_54();                                 // [21] 0x5EAA5C
    virtual void vfunc_58();                                 // [22] 0x5EABB0
    virtual void vfunc_5C(Unk63BBB4Shape* shape, s32 index); // [23] 0x5EA250

    /* 0x04 */ Unk63BCE4Owner* unk_04;
    /* 0x08 */ Unk5EDC08* unk_08;
    /* 0x0C */ Unk63BCE4MaterialFile* unk_0C;
    /* 0x10 */ Unk63BBB4Resource* res;
    /* 0x14 */ Unk140E10* unk_14; // what slot 19 hands res->unk_68
    /* 0x18 */ u8 mode;           // FUN_005eac24's
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A; // slot 17 calls FUN_005e95d4 while it is set
    /* 0x1B */ char unk_1B[0x9];
    /* 0x24 */ Unk5E6C30* unk_24; // one per material
    /* 0x28 */ char unk_28[0x8];
    /* 0x30 */ Unk5E373CEntry* unk_30; // one per material, as Unk63BBB4's unk_34
    /* 0x34 */ char unk_34[0x4];
    /* 0x38 */ s32 meshCount;
    /* 0x3C */ s32 jointCount;
    /* 0x40 */ s8* jointShown; // jointCount flags
    /* 0x44 */ char unk_44[0x110];
    /* 0x154 */ Unk12593C* unk_154; // one per material
    /* 0x158 */ char unk_158[0x8];
    /* 0x160 */ Unk1565E4* unk_160; // one per material
    /* 0x164 */ u8 unk_164;         // slot 11 clears it
};

extern "C" {
u32* FUN_001565e4(Unk1565E4* self, u32* cur);                                // 0x1565E4: returns the new cur
void FUN_005e9c7c(struct Unk63BCE4* self, Unk63BBB4Shape* shape, s32 index); // 0x5E9C7C
void FUN_005e9254(struct Unk63BCE4* self);                                   // 0x5E9254: draws
// 0x5EA054: as Unk63BBB4's FUN_005e40a0
void FUN_005ea054(struct Unk63BCE4* self, Unk63BBB4Mesh* mesh, s32 index, s32 offset);
void FUN_005e6c30(Unk5E6C30* self, Unk63BBB4Resource* res);             // 0x5E6C30
void FUN_005e6ce8(Unk5E6C30* self, s32 index, u8 value);                // 0x5E6CE8
void FUN_005e6ee4(Unk5E6C30* self, Unk63BBB4Resource* res, void* arg2); // 0x5E6EE4
void FUN_005e8000(Unk63BBB4Resource* res, MtxF* mtx);                   // 0x5E8000
void FUN_005e95d4(struct Unk63BCE4* self);                              // 0x5E95D4

// Write a material's registers through the buffer in use.
void FUN_005e6648(Unk140E10* self, const Unk5E6C30* material); // 0x5E6648
void FUN_005e67dc(Unk140E10* self, const Unk5E6C30* material); // 0x5E67DC
void FUN_005e6858(Unk140E10* self, const Unk5E6C30* material); // 0x5E6858
void FUN_005e6894(Unk140E10* self, const Unk5E6C30* material); // 0x5E6894: its color

// What those write, except the last. Each returns the new cur.
u32* FUN_0060afb4(const Unk5E6C30* self, u32* cur, s32 arg2); // 0x60AFB4
u32* FUN_0060b364(const Unk5E6C30* self, u32* cur);           // 0x60B364
u32* FUN_0060b224(const Unk5E6C30* self, u32* cur);           // 0x60B224
}

#endif
