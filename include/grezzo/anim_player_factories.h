// Three small classes that each construct one kind of animation player in memory they are given, and report its size.
// The function at 0x1097F4 builds one of each inside the object it initializes, and keeps pointers to the three. No
// assert string names them, so the file name is a placeholder (docs/grezzo_classes.md). Slots 0 and 1 (the destructors)
// are 0 in both vtables: --vfe removed them.
#ifndef MM3D_ANIM_PLAYER_FACTORIES_H
#define MM3D_ANIM_PLAYER_FACTORIES_H

#include "global.h"

// The class whose vtable address point is 0x63C018: a 72-byte animation player (its constructor gets its targets from
// FUN_001ccdb4, as AnimPlayer's destructor returns them). Only its constructor is declared.
struct Unk63C018 {
    Unk63C018(void* arg); // 0x5EE0CC: reads arg's +0x24
};

// What a Unk63BF7C plays: a resource whose file holds, at the offset in its word at +0x20, the frame count and a loop
// flag. Which file type it is is not known yet.
struct Unk63BF7CAnimFile {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ u32 animOffset;
};

struct Unk63BF7CAnim {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 frameCount;
    /* 0x14 */ u8 loop;
};

struct Unk63BF7CResource {
    /* 0x0 */ void* vtable;
    /* 0x4 */ Unk63BF7CAnimFile* file;
};

// The class whose vtable address point is 0x63BF7C: a 28-byte animation player with AnimPlayer's first fields (its
// constructor sets the same defaults). Its vtable has 8 slots and 4 zeros; slot 1 is 0 (--vfe).
struct Unk63BF7C {
    Unk63BF7C(void* arg);  // 0x5EC70C: stores arg at +0x08; the table's row at 0x5EC704 covers it too
    virtual ~Unk63BF7C();  // [0] 0x5EC750 (empty)
    virtual void Step();   // [2] 0x5EC584
    virtual void Update(); // [3] 0x5EC5BC
    virtual void SetAnim(Unk63BF7CResource* anim); // [4] 0x5EC6B4
    virtual void SetLoop(u8 loop);                 // [5] 0x5EC704
    virtual void SetFrame(f32 frame);              // [6] 0x5EC4CC: stores the frame and falls into FUN_005ec4d4
    virtual void SetSpeed(f32 speed);              // [7] 0x5EC5B4
    void FUN_005ec4d4(); // 0x5EC4D4: wraps or holds the frame; inside the table's row at 0x5EC4CC

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void* model;
    /* 0x0C */ Unk63BF7CResource* anim;
    /* 0x10 */ f32 frame;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u8 loop;
    /* 0x19 */ u8 paused;
    /* 0x1A */ u8 done;
    /* 0x1B */ u8 autoStep;
};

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

// The object whose constructor is at 0x1097F4: it holds one of each factory above and a pointer to each. Not named:
// no caller of the constructor is read yet.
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
}; // size = 0x54 at least

#endif
