// The classes whose vtable address points are 0x63B378 and 0x63B70C (headers at 0x63B370 and 0x63B704): they share
// slots 7 and 9 (0x5D40DC, 0x5D3E84), so a common base, and are laid out as the class at 0x63B2AC is
// (include/grezzo/class_0063b2ac.h). Slot 7 steps three counters up to their limits; each slot 2 says whether
// unk_11D is set, or unk_98 is and the class's own byte has reached 3. No assert string names them.
#ifndef MM3D_CLASS_0063B378_H
#define MM3D_CLASS_0063B378_H

#include "global.h"
#include "grezzo/link_list.h"

// A count that steps up to a limit.
struct Unk63B378Counter {
    void Step() {
        if (count < limit) {
            count++;
        }
    }

    /* 0x00 */ s32 limit;
    /* 0x04 */ s32 count;
};

// What the objects are linked into through their link at 0xF4: two lists.
struct Unk63B378Owner {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ LinkList list1;
    /* 0x14 */ LinkList list2;
};

struct Unk63B378Base {
    virtual void vfunc_00() = 0;
    virtual void vfunc_04() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_0C() = 0;
    virtual void vfunc_10() = 0; // [4]

    void FUN_005d40dc(); // [7] 0x5D40DC: steps the three counters
    void FUN_005d3e84(); // [9] 0x5D3E84

    // unk_50 plus unk_99, from 0 to 127: list1 is kept in this order.
    s32 GetPriority() {
        s32 priority = unk_99 + unk_50;

        if (priority > 127) {
            priority = 127;
        } else if (priority < 0) {
            priority = 0;
        }
        return priority;
    }

    static Unk63B378Base* FromLink(LinkNode* node) {
        return (Unk63B378Base*)((u8*)node - 0xF4);
    }
    void FUN_005d41ec(); // 0x5D41EC

    /* 0x004 */ char unk_004[0x14];
    /* 0x018 */ void* unk_018; // what holds unk_10C's list; FUN_00193e10 clears it
    /* 0x01C */ char unk_01C[0x34];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ char unk_054[0x18];
    /* 0x06C */ Unk63B378Counter unk_6C;
    /* 0x074 */ char unk_074[0x18];
    /* 0x08C */ Unk63B378Counter unk_8C;
    /* 0x094 */ char unk_094[0x4];
    /* 0x098 */ u8 unk_98;
    /* 0x099 */ u8 unk_99;
    /* 0x09A */ char unk_09A[0x22];
    /* 0x0BC */ Unk63B378Counter unk_BC;
    /* 0x0C4 */ char unk_0C4[0x30];
    /* 0x0F4 */ LinkNode link;
    /* 0x0FC */ char unk_0FC[0x10];
    /* 0x10C */ LinkNode unk_10C; // the link FUN_00193dec takes out of unk_018's list
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ Unk63B378Owner* owner;
    /* 0x11C */ u8 unk_11C;
    /* 0x11D */ u8 unk_11D;
};

struct Unk63B378 : Unk63B378Base {
    void FUN_005d53c0(); // [1] 0x5D53C0: moves the object from list1 to list2 once unk_11C is set
    void FUN_005d5170(); // [6] 0x5D5170: moves the object to its place by priority in list1
    bool FUN_0060bb90(); // [2] 0x60BB90

    /* 0x11E */ char unk_11E[0x16A];
    /* 0x288 */ u8 unk_288;
};

struct Unk63B70C : Unk63B378Base {
    void FUN_005db0dc(); // [1] 0x5DB0DC: as Unk63B378's slot 1
    void FUN_005dafcc(); // [6] 0x5DAFCC: as Unk63B378's slot 6
    bool FUN_0060eda8(); // [2] 0x60EDA8

    /* 0x11E */ char unk_11E[0xA2];
    /* 0x1C0 */ u8 unk_1C0;
};

#endif
