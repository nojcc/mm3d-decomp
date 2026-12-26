// The class whose vtable address point is 0x63BBB4 (header at 0x63BBAC): a model with a shown flag per joint. No assert
// string names it. The class at 0x63BE00 derives from it. Slot 2 is 0 (--vfe).
#ifndef MM3D_CLASS_0063BBB4_H
#define MM3D_CLASS_0063BBB4_H

#include "global.h"

// A resource's +0x4E4. FUN_00610ab0 returns unk_40 / unk_38 while unk_85 is set, else 1.
struct Unk610AB0 {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ char unk_44[0x41];
    /* 0x85 */ s8 unk_85;
};

// What a model's +0x10 points to: something its models share, with a count of them.
struct Unk63BBB4Resource {
    /* 0x000 */ char unk_000[0x5];
    /* 0x005 */ s8 unk_05; // vfunc_58 does its work only while it is set
    /* 0x006 */ u8 unk_06; // FUN_0061867c builds the model's unk_A0 (slot 3) only while it is clear
    /* 0x007 */ char unk_007[0x61];
    /* 0x068 */ void* unk_68;
    /* 0x06C */ char unk_06C[0x3];
    /* 0x06F */ u8 unk_6F; // Unk63BCE4's slot 11 clears it
    /* 0x070 */ char unk_070[0x474];
    /* 0x4E4 */ Unk610AB0* unk_4E4;
    /* 0x4E8 */ char unk_4E8[0xD];
    /* 0x4F5 */ u8 useCount;

    // One instruction each, so armlink's --inline put the instruction at every call and --remove dropped them.
    s8 GetUnk05(); // vfunc_58's test
    void* GetUnk68();
};

// What slot 25 is handed: the shape's data comes first.
struct Unk63BBB4ShapeData {
    /* 0x000 */ char unk_000[0x2];
    /* 0x002 */ u8 unk_002; // slot 18 of Unk63BCE4 hands it on with the resource's unk_05
    /* 0x003 */ char unk_003[0x1];
    /* 0x004 */ u8 unk_004; // 3 is told apart (Unk63BE00's slot 27)
    /* 0x005 */ s8 unk_005;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ char unk_008[0x4];
    /* 0x00C */ u16 type;
    /* 0x00E */ s16 count;
    /* 0x010 */ char unk_010[0x121];
    /* 0x131 */ u8 unk_131; // out of 255
    /* 0x132 */ u16 unk_132;
};

struct Unk63BBB4Shape {
    /* 0x00 */ Unk63BBB4ShapeData* data;
};

struct Unk63BCE4Owner; // include/grezzo/class_0063bce4.h

struct Unk63BBB4 {
    virtual ~Unk63BBB4();                          // [0] 0x5E526C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08();                       // [2] 0
    virtual void vfunc_0C();                       // [3] 0x5E4F1C: FUN_005e4f24(this, 0)
    virtual void vfunc_10();                       // [4] 0x5E5260
    virtual void FUN_005e3a9c(s32 index);          // sets jointShown[index] if index < jointCount; [5] 0x5E3A9C
    virtual void FUN_005e4084(s32 index);          // clears it; [6] 0x5E4084
    virtual s8 FUN_006106fc(s32 index);            // returns it, 0 past jointCount; [7] 0x6106FC
    virtual s32 vfunc_20();                        // [8] 0x6106F4: jointCount
    virtual Unk63BBB4Resource* vfunc_24();         // [9] 0x610800 (Unk63BCE4's slot 9 too): res
    virtual void vfunc_28(Unk63BBB4Resource* res); // [10] 0x5E5ACC (Unk63BCE4's slot 10 too): swaps res, counting users
    virtual void vfunc_2C();                       // [11] 0x5E3980: clears unk_160
    virtual Unk63BCE4Owner* vfunc_30();            // [12] 0x610808: unk_04; Unk63BCE4 shares slots 12 to 15
    virtual void vfunc_34(void* arg);              // [13] 0x5E5ABC: sets unk_08
    virtual void vfunc_38(void* arg);              // [14] 0x5E5B00: sets unk_0C
    virtual void vfunc_3C(void* arg);              // [15] 0x5E5AC4: sets unk_14
    virtual void vfunc_40(u8 arg);                 // [16] 0x5E3734: sets unk_19
    virtual void vfunc_44();                       // [17] 0x610714
    virtual void vfunc_48();                       // [18] 0x5E48B8
    virtual void vfunc_4C();                       // [19] 0x5E3BAC
    virtual void vfunc_50();                       // [20] 0x5E50A0
    virtual void vfunc_54(Unk63BBB4Shape* shape, s32 index); // [21] 0x5E63E0
    virtual void vfunc_58();                                 // [22] 0x5E5060
    virtual void vfunc_5C();                                 // [23] 0x5E495C
    virtual void vfunc_60();                                 // [24] 0x5E4D5C
    virtual void vfunc_64(Unk63BBB4Shape* shape); // [25] 0x5E4EB0: sets flags bits 2 and 3 from the shape's type
    virtual void vfunc_68();                      // [26] 0x5E373C

    /* 0x04 */ Unk63BCE4Owner* unk_04;
    /* 0x08 */ void* unk_08;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ Unk63BBB4Resource* res;
    /* 0x14 */ void* unk_14; // what vfunc_58 hands res->unk_68
    /* 0x18 */ char unk_18[0x1];
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ char unk_1A[0x26];
    /* 0x40 */ s32 jointCount;
    /* 0x44 */ s8* jointShown; // jointCount flags
    /* 0x48 */ char unk_48[0xF8];
    /* 0x140 */ u32 flags;
    /* 0x144 */ char unk_144[0x1C];
    /* 0x160 */ u8 unk_160; // slot 20 reads it, Unk63BE00's sets it
};

extern "C" {
void FUN_005e6948(void* model, void* arg); // 0x5E6948
void FUN_005e6600(void* model);            // 0x5E6600
void FUN_00157328(void* model, u32 flags); // 0x157328
f32 FUN_00610ab0(Unk610AB0* self);         // 0x610AB0
}

#endif
