// The class whose vtable address point is 0x63C030 (header at 0x63C028). No assert string and no
// zeldaret counterpart name it, so the names here are placeholders (docs/grezzo_classes.md).
// The base class, whose destructor is 0x1421B8, is not declared yet: these two methods do not call it.
#ifndef MM3D_CLASS_0063C030_H
#define MM3D_CLASS_0063C030_H

#include "global.h"

struct Unk63C030;

// The object at +0x94. The method at 0x5EEA20 calls its virtual at +0x10.
// What the object at +0x94 points to at +0x58C.
struct Unk63C030ChildState {
    /* 0x00 */ char unk_00[0x6F];
    /* 0x6F */ u8 unk_6F; // FUN_005e5b08 clears it
};

struct Unk63C030Child {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();

    /* 0x004 */ char unk_004[0x3];
    /* 0x007 */ u8 unk_007; // FUN_005e5c64 sets it when the level changes
    /* 0x008 */ char unk_008[0x3];
    /* 0x00B */ u8 unk_00B; // FUN_005e5b08 clears it
    /* 0x00C */ char unk_00C[0x580];
    /* 0x58C */ struct Unk63C030ChildState* unk_58C;
};

// The argument of the method at 0x5EEA08. It calls this object's virtual at +0x10. Slot 2 of each class in the family
// calls the slot of this object that takes its own class: Model's slot 2 (0x5EC1AC) calls slot 3 with the model.
struct Unk63C030Visitor {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(Unk63C030* obj); // 0x5EED7C calls this slot
    virtual void vfunc_0C(struct Model* model);
    virtual void vfunc_10(Unk63C030* obj);
    virtual void vfunc_14(struct Unk63BFE4* obj); // Unk63BFE4's slot 2 (0x5EDAD4) calls this slot
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(struct Unk63BDA0* obj); // Unk63BDA0's slot 2 (0x5EB46C) calls this slot
};

// What the object at +0x90 points to first.
struct Unk63C030ModelInfo {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 maxLevel; // 0 means 4
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u16 unk_20; // FUN_00610a88 tests it for 0
};

struct Unk63C030Model {
    /* 0x00 */ Unk63C030ModelInfo* info;
};

extern "C" {
void FUN_001ee5ac(MtxF* dest, const MtxF* src, const Vec3f* scale); // 0x1EE5AC
void FUN_0021b640(MtxF* dest, const MtxF* mf, const MtxF* src);     // 0x21B640
void FUN_001c7f54(MtxF* dest, const Vec3f* v, const MtxF* src);     // 0x1C7F54
}

// A matrix that is set to another one scaled, which buildScaled and vfunc_34 both do. The names are placeholders.
struct Unk63C030Mtx : MtxF {
    void SetScaled(const MtxF& mtx, const Vec3f& scale) {
        FUN_001ee5ac(this, &mtx, &scale);
    }
};

// Slots in order. The destructor (slot 0, 0x5EED1C) is the key function and is not defined in
// this header's user yet, so the vtable is not emitted.
struct Unk63C030 {
    virtual ~Unk63C030();                                 // [0] 0x5EED1C, [1] 0 (--vfe removed the deleting one)
    virtual void FUN_005eea08(Unk63C030Visitor* visitor); // [2] 0x5EEA08
    virtual void vfunc_0C();                              // [3] 0x5EE63C
    virtual void vfunc_10();                              // [4] 0x610A78
    virtual void vfunc_14();                              // [5] 0: --vfe removed it
    virtual void vfunc_18();                              // [6] 0x610A80
    virtual void vfunc_1C(MtxF* mtx);                     // [7] 0x5EED6C
    virtual void vfunc_20();                              // [8] 0: --vfe removed it
    virtual void FUN_005ee47c(Vec3f* v);                  // [9] 0x5EE47C
    virtual void vfunc_28();                              // [10] 0x5EED94
    // [11] 0x5EEA5C: takes unk_84 through the first matrix (FUN_00224540), may copy the second to unk_D4 or
    // build unk_D4 to face the point
    virtual void vfunc_2C(MtxF* arg1, MtxF* arg2, Vec3f* arg3);
    virtual void vfunc_30(); // [12] 0x5EEA20
    virtual void vfunc_34(); // [13] 0x5EE720

    // Not slots of this vtable. 0x5EED7C and 0x5EED3C sit in the base vtable at 0x63C094.
    void FUN_005eed7c(Unk63C030Visitor* visitor); // 0x5EED7C
    void buildScaled();                           // 0x5EED3C
    void FUN_005ee604(s32 level);                 // 0x5EE604: sets level if the model allows it
    u32 FUN_005ee844();                           // 0x5EE844: FUN_001807d8 of unk_90

    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ MtxF unk_18;
    /* 0x48 */ Unk63C030Mtx unk_48;
    /* 0x78 */ Vec3f unk_78;
    /* 0x84 */ Vec3f unk_84;
    /* 0x90 */ Unk63C030Model* unk_90;
    /* 0x94 */ Unk63C030Child* unk_94;
    /* 0x98 */ Vec3f unk_98; // three words copied through core registers
    /* 0xA4 */ MtxF unk_A4;
    /* 0xD4 */ MtxF unk_D4;
    /* 0x104 */ Unk63C030Mtx unk_104;
    /* 0x134 */ char unk_134[0x7C];
    /* 0x1B0 */ MtxF unk_1B0; // FUN_004f9854 copies a matrix there (0x4F99B0)
    /* 0x1E0 */ char unk_1E0[0x60];
    /* 0x240 */ u32 unk_240;
    /* 0x244 */ s32 level; // Unk63BC9C::vfunc_30 runs this class's only while it is not 0; FUN_005ee604 sets it
    /* 0x248 */ u32 unk_248;
};

extern "C" {
void FUN_005e5b08(Unk63C030Child* self); // 0x5E5B08
bool FUN_00610a88(Unk63C030* self);      // 0x610A88
}

extern "C" Unk63C030* FUN_001fd604(u32 arg0, class Unk79CEC0* list, void* model, s32 arg3); // 0x1FD604
extern "C" Unk63C030* FUN_00167120(u32 arg0, class Unk79CEC0* list, void* arg2, s32 arg3);  // 0x167120

#endif
