// The class whose vtable address point is 0x63AB30 (header at 0x63AB28). No assert string names it. It is the root
// of the layout classes below: the class at 0x63C814 derives from it, and the classes at 0x63C138 to 0x63C288
// from that one. Its slot 4 (0x161AB4) stays the same in all of them. The fields up to 0x16C are its own: its
// slot 4 reads the parts and the flag at 0x164.
#ifndef MM3D_CLASS_0063AB30_H
#define MM3D_CLASS_0063AB30_H

#include "global.h"

// The identity the layouts' code hands to a layout's slot 4: a COMDAT static of its own, apart from
// Mtx34::Identity()'s.
inline const Mtx34& UiLayout_IdentityMtx() {
    static const Mtx34 sIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    return sIdentity;
}

// The word at +0x20 of an entry is a class whose virtual at offset 0x24 takes the argument.
struct Unk63AB30Child {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C(void* arg);
    virtual void vfunc_20();
    virtual void vfunc_24(void* arg);
};

struct Unk63AB30Entry {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ const char* name;
    /* 0x14 */ void* unk_14; // FUN_00169e74: kind 0 when set
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ Unk63AB30Child* child; // kind 1
    /* 0x24 */ u16 unk_24;            // kind 2 unless 0xFFFF
    /* 0x26 */ char unk_26[0x2];
    /* 0x28 */ void* unk_28; // kind 3 when set
};

struct Unk63AB30Part {
    /* 0x00 */ char unk_00[0x0A];
    /* 0x0A */ u8 unk_0A;
};

struct Unk63AB30 {
    Unk63AB30();                    // 0x5C5910
    virtual ~Unk63AB30();           // [0] 0x5C595C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5C5810
    virtual void vfunc_0C();        // [3] 0x5C53EC
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, s32 extra); // [4] 0x161AB4

    /* 0x04 */ void* unk_04;
    /* 0x08 */ UiWidget root;
    /* 0x144 */ struct Unk63AC50** unk_144; // the panes (include/grezzo/class_0063aa60.h)
    /* 0x148 */ s32 unk_148;                // how many
    /* 0x14C */ Unk63AB30Part** parts;
    /* 0x150 */ s32 partCount;
    /* 0x154 */ Unk63AB30Entry** entries;
    /* 0x158 */ s32 entryCount;
    /* 0x15C */ void* unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 unk_164;
    /* 0x165 */ char unk_165[0x3];
    /* 0x168 */ void* unk_168;
};

extern "C" {
void FUN_001caaf4(void* sub);                                                  // 0x1CAAF4
void FUN_00179e7c(Unk63AB30Part* part, f32 speed);                             // 0x179E7C
void FUN_0017ffd4(Unk63AB30Part* part, Unk63AB30* self);                       // 0x17FFD4
void FUN_00179f00(void* sub, void* a, void* b, void* c, f32 speed, s32 extra); // 0x179F00
void* FUN_001b41e4(Unk63AB30* layout, s32 index);                              // 0x1B41E4: one of entries, or NULL
void* FUN_0013be58(UiWidget* root, const char* name);                          // 0x13BE58: a widget by name
void* FUN_0060ade8(Unk63AB30* layout, const char* name);                       // 0x60ADE8: the same from a layout
void* FUN_0060adf0(UiWidget* widget, const char* name);                        // 0x60ADF0: the search it goes on into
s32 FUN_00169e74(Unk63AB30Entry* entry); // 0x169E74: the entry's kind, 1 for one that holds a layout
}

extern u8 D_0061D7E4[]; // UiLayout_Calc's second argument to slot 4

#endif
