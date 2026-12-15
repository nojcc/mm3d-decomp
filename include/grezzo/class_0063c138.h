// The class whose vtable address point is 0x63C138 (header at 0x63C130). No assert string names
// it. 0x5FD858 is slot 3. The destructor is not defined here, so this file does not emit the vtable.
#ifndef MM3D_CLASS_0063C138_H
#define MM3D_CLASS_0063C138_H

#include "global.h"

// The word at +0x20 of an entry is a class whose virtual at offset 0x24 takes the argument.
struct Unk63C138Child {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24(void* arg);
};

struct Unk63C138Entry {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ Unk63C138Child* child;
};

struct Unk63C138Part {
    /* 0x00 */ char unk_00[0x0A];
    /* 0x0A */ u8 unk_0A;
};

struct Unk63C138 {
    virtual ~Unk63C138();           // [0] 0x5FD890 (a pad row), [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5FD538
    virtual void vfunc_0C();        // [3] 0x5FD858
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, f32 extra); // [4] 0x161AB4
    virtual void vfunc_14();                                                // [5] 0x5FD558
    virtual void vfunc_18();                                                // [6] 0x5FD594
    virtual void FUN_005f004c();                                            // [7] 0x5F004C
    virtual void vfunc_20();                                                // [8] 0x5FD590
    virtual void vfunc_24(void* arg); // [9] 0x5FD7FC, also slot 9 of the vtable at 0x63C168

    /* 0x04 */ void* unk_04;
    /* 0x08 */ char unk_08[0x144];
    /* 0x14C */ Unk63C138Part** parts;
    /* 0x150 */ s32 partCount;
    /* 0x154 */ Unk63C138Entry** entries;
    /* 0x158 */ s32 entryCount;
    /* 0x15C */ char unk_15C[0x8];
    /* 0x164 */ u8 unk_164;
    /* 0x165 */ char unk_165[0x7];
    /* 0x16C */ u32 unk_16C;
};

extern "C" {
void FUN_005c53ec(Unk63C138* self);                                            // 0x5C53EC
void FUN_005c5810(Unk63C138* self, Vec3f v);                                   // 0x5C5810
void FUN_001caaf4(void* sub);                                                  // 0x1CAAF4
void FUN_00179e7c(Unk63C138Part* part, f32 speed);                             // 0x179E7C
void FUN_0017ffd4(Unk63C138Part* part, Unk63C138* self);                       // 0x17FFD4
void FUN_00179f00(void* sub, void* a, void* b, void* c, f32 speed, f32 extra); // 0x179F00
void* FUN_00169cfc(void* layout, const char* name);                            // 0x169CFC
extern char D_006B0AF0[];                                                      // "main"
extern char D_006B0AF5[];                                                      // "blink_ani"
}

#endif
