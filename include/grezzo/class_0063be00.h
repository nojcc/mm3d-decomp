// The class whose vtable address point is 0x63BE00 (header at 0x63BDF8). No assert string names it. It derives from
// Unk63BBB4: its destructor (0x5E5268) falls into that one's, and slots 3 to 16 are that class's.
#ifndef MM3D_CLASS_0063BE00_H
#define MM3D_CLASS_0063BE00_H

#include "grezzo/class_0063bbb4.h"

// What FUN_00167970 is handed: FUN_005ec03c clears unk_00. The class name is not known. SetUnk04 and the destructor are
// one instruction each, so armlink's --inline put that instruction, or a NOP, at the call (symbols/removed.csv).
struct Unk167970 {
    ~Unk167970();
    void SetUnk04(u8 value);

    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ char unk_05[0xF];
}; // size = 0x14

struct Unk63BE00 : Unk63BBB4 {
    virtual ~Unk63BE00();                                    // [0] 0x5E5268, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_50();                                 // [20] 0x5EBE74
    virtual void vfunc_54(Unk63BBB4Shape* shape, s32 index); // [21] 0x5EBA58
    virtual void vfunc_64(Unk63BBB4Shape* shape);            // [25] 0x5EBE04: the same code as Unk63BBB4's
    virtual void vfunc_6C(Unk63BBB4Shape* shape);            // [27] 0x5EBB78

    /* 0x161 */ char unk_161[0x2B];
    /* 0x18C */ u8 unk_18C; // vfunc_50 clears it, vfunc_54 sets it
};

// Uniforms vfunc_54 sends, four words each.
extern s32 D_006A4128[];
extern s32 D_007BBF08[];
extern s32 D_007BBF18[];

extern "C" {
void FUN_005ec03c(Unk167970* self);                              // 0x5EC03C
void FUN_00167970(void* model, Unk167970* arg1);                 // 0x167970
void FUN_001578bc(void* model);                                  // 0x1578BC
void FUN_001578fc(void* model, s32 index, s32 count, s32* data); // 0x1578FC
void FUN_00157860(void* model, s32 arg1);                        // 0x157860
void FUN_001677d0(void* model, s32 arg1, s32 arg2, s32 arg3);    // 0x1677D0
void FUN_005ecbc0(void* model, s32 arg1, f32 arg2, f32 arg3);    // 0x5ECBC0
u32 FUN_006103f8(Unk63BBB4Shape* shape);                         // 0x6103F8: its GL cull face
void FUN_00140d18(void* model, s32 arg1, u32 cullFace);          // 0x140D18
void FUN_005ecb30(void* model, s32 arg1, s32 arg2, s32 arg3);    // 0x5ECB30
void FUN_001570a4(void* model, s32 arg1, f32 arg2, u16 arg3);    // 0x1570A4
void FUN_005ecd3c(void* model, s32 arg1);                        // 0x5ECD3C
void FUN_005ecda4(void* model, f32 arg1);                        // 0x5ECDA4
void FUN_005e6818(struct Unk5E6818* model);                      // 0x5E6818
void FUN_005e63a4(void* model, f32 arg1, s8 arg2);               // 0x5E63A4
}

#endif
