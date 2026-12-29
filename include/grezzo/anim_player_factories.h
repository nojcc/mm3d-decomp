// Three small classes that each construct one kind of animation player in memory they are given, and report its size.
// The function at 0x1097F4 builds one of each inside the object it initializes, and keeps pointers to the three. No
// assert string names them, so the file name is a placeholder (docs/grezzo_classes.md). Slots 0 and 1 (the destructors)
// are 0 in both vtables: --vfe removed them.
#ifndef MM3D_ANIM_PLAYER_FACTORIES_H
#define MM3D_ANIM_PLAYER_FACTORIES_H

#include "global.h"
#include "grezzo/class_0063a7d4.h"

struct Unk63BDE4; // a limb callback object, include/grezzo/class_0063a7d4.h

// The file a model's skeleton is made from, as far as the count of its joints.
struct Unk63C018Header {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 jointCount;
};

struct Unk63C018File {
    /* 0x0 */ Unk63C018Header* header;
    /* 0x4 */ struct Unk63C018Joint* joints;
    /* 0x8 */ void* unk_8;
};

// One joint of the file.
struct Unk63C018Joint {
    /* 0x00 */ char unk_00[0x2C];
}; // size = 0x2C

// What FUN_00610174 and FUN_00229fdc read a joint through.
struct Unk63C018JointRef {
    Unk63C018JointRef() {
    }
    Unk63C018JointRef(Unk63C018File* file, s32 i) : joint(&file->joints[i]), unk_4(file->unk_8) {
    }

    /* 0x0 */ Unk63C018Joint* joint;
    /* 0x4 */ void* unk_4;
};

// One joint's pose.
struct Unk63C018Pose {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ Vec3f unk_18;
}; // size = 0x24

// The one block the skeleton's tables are cut from, front to back.
struct Unk63C018Arena {
    Unk63C018Arena() : size(0), start(NULL), cursor(NULL) {
    }

    void Init(void* mem, s32 memSize) {
        block = mem;
        size = memSize;
        start = (u8*)mem;
        cursor = (u8*)mem;
    }

    template <typename T> T* Alloc(s32 count) {
        T* result = (T*)cursor;

        cursor += count * sizeof(T);
        return result;
    }

    /* 0x0 */ void* block;
    /* 0x4 */ s32 size;
    /* 0x8 */ u8* start;
    /* 0xC */ u8* cursor;
}; // size = 0x10

// The class whose vtable address point is 0x63C018: a model's skeleton (Model's +0x90). Its constructor takes the
// joints from arg's +0x24 and makes the tables below, 0xF0 bytes a joint, in one block from the allocator.
struct Unk63C018 {
    Unk63C018(void* arg);             // 0x5EE0CC
    virtual ~Unk63C018();             // [0] 0x5EE33C, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(MtxF* mtx); // [2] 0x5EDDAC: Model_Update passes the model's unk_48

    /* 0x04 */ s32 unk_04; // the constructor sets 1
    /* 0x08 */ void* unk_08;
    /* 0x0C */ Unk63C018File* file;  // arg's +0x24
    /* 0x10 */ MtxF* unk_10;         // one per joint
    /* 0x14 */ Unk63C018Pose* poses; // one per joint
    /* 0x18 */ MtxF* unk_18;         // one per joint
    /* 0x1C */ MtxF* jointMtxs;      // one per joint (FUN_00239320)
    /* 0x20 */ Vec3f* unk_20;        // one per joint, set to 1, 1, 1: scales
    /* 0x24 */ MtxF* unk_24;
    /* 0x28 */ char unk_28[0x8];
    /* 0x30 */ Unk63C018Arena arena;    // what the tables are in
    /* 0x40 */ Unk63BDE4* limbCallback; // FUN_0020af54 sets it
    /* 0x44 */ Unk63BDE4 unk_44;
}; // size = 0x48

// The class whose vtable address point is 0x63BF7C: a 28-byte animation player with AnimPlayer's first fields (its
// constructor sets the same defaults). Its vtable has 8 slots and 4 zeros; slot 1 is 0 (--vfe). A model's +0x94.
struct Unk63BF7C {
    Unk63BF7C(void* arg);  // 0x5EC70C: stores arg at +0x08; the table's row at 0x5EC704 covers it too
    virtual ~Unk63BF7C();  // [0] 0x5EC750 (empty)
    virtual void Step();   // [2] 0x5EC584
    virtual void Update(); // [3] 0x5EC5BC
    virtual void SetAnim(CsabResource* anim); // [4] 0x5EC6B4
    virtual void SetLoop(u8 loop);            // [5] 0x5EC704
    virtual void SetFrame(f32 frame);         // [6] 0x5EC4CC: stores the frame and falls into FUN_005ec4d4
    virtual void SetSpeed(f32 speed);         // [7] 0x5EC5B4
    void FUN_005ec4d4();                      // 0x5EC4D4: wraps or holds the frame; inside the table's row at 0x5EC4CC

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ Unk63C018* skeleton; // what the constructor is given
    /* 0x0C */ CsabResource* anim;
    /* 0x10 */ f32 frame;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u8 loop;
    /* 0x19 */ u8 paused;
    /* 0x1A */ u8 done;
    /* 0x1B */ u8 autoStep;
};

// What a material animation plays on; FUN_001fd6f4 makes one for each model it builds. FUN_0021a278 (0x21A278) fills it
// in.
struct Unk17DE10 {
    /* 0x0 */ void* unk_0; // FUN_0021a278's argument
    /* 0x4 */ void* unk_4; // 0x180 bytes for each entry the argument's file counts
}; // size = 0x8

// The class whose vtable address point is 0x63BF08: constructs a Unk63C018.
struct Unk63BF08 {
    virtual ~Unk63BF08();                            // [0] and [1] 0
    virtual void FUN_005ec2f4(void* mem, void* arg); // [2] 0x5EC2F4: constructs a Unk63C018 from arg in mem
    virtual u32 vfunc_0C();                          // [3] 0x6109B4: returns 72, the size of a Unk63C018
};

// The class whose vtable address point is 0x63BFB4: constructs an AnimPlayer.
struct Unk63BFB4 {
    virtual ~Unk63BFB4();                            // [0] and [1] 0
    virtual void FUN_005ec754(void* mem, void* arg); // [2] 0x5EC754: constructs an AnimPlayer in mem
    virtual u32 vfunc_0C();                          // [3] 0x610A54: returns 164, the size of an AnimPlayer
};

// The class whose vtable address point is 0x63BFCC: constructs a Unk63BF7C.
struct Unk63BFCC {
    virtual ~Unk63BFCC();                            // [0] and [1] 0
    virtual void FUN_005ec764(void* mem, void* arg); // [2] 0x5EC764: constructs a Unk63BF7C from arg in mem
    virtual u32 vfunc_0C();                          // [3] 0x610A5C: returns 28, the size of a Unk63BF7C
};

// Three words that the constructor below zeroes together, at +0x00 and at +0x30. Their role is not read yet; the
// struct is inferred only from the constructor's code (one group of stores each).
struct Unk1097F4Words {
    Unk1097F4Words() : unk_00(NULL), unk_04(NULL), unk_08(0) {
    }

    /* 0x0 */ void* unk_00;
    /* 0x4 */ void* unk_04;
    /* 0x8 */ u32 unk_08;
}; // size = 0xC

// The object whose constructor is at 0x1097F4: it holds one of each factory above and a pointer to each. It is what
// makes the models: D_006A3A48's unk_20, which FUN_001f19e8 returns and FUN_001fd6f4 takes. 0x105B40 makes it.
struct Unk1097F4 {
    Unk1097F4(); // 0x1097F4

    /* 0x00 */ Unk1097F4Words unk_00;
    /* 0x0C */ u32 unk_0C[8];
    /* 0x2C */ u8 unk_2C;
    /* 0x30 */ Unk1097F4Words unk_30;
    /* 0x3C */ Unk63BF08* factory0Ptr;
    /* 0x40 */ Unk63BFCC* factory1Ptr;
    /* 0x44 */ Unk63BFB4* factory2Ptr;
    /* 0x48 */ Unk63BF08 factory0;
    /* 0x4C */ Unk63BFCC factory1;
    /* 0x50 */ Unk63BFB4 factory2;
}; // size = 0x54

extern "C" {
void FUN_00610174(const Unk63C018JointRef& ref, MtxF* mtx);                             // 0x610174
void FUN_00229fdc(const Unk63C018JointRef& ref, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3); // 0x229FDC
void FUN_005edb7c(Unk63C018* skeleton);                                                 // 0x5EDB7C
void FUN_0021aa24(Unk63C018* skeleton, Unk63C018Pose* poses);                           // 0x21AA24
void FUN_005e2734(CsabResource* anim, Unk63C018Pose* poses, f32 frame); // 0x5E2734: every joint's pose at the frame
// 0x22956C: one joint's pose and matrix at the frame; Update passes 7 for the last.
void FUN_0022956c(CsabResource* anim, s32 joint, Unk63C018Pose* pose, MtxF* mtx, f32 frame, s32 arg5);
}

#endif
