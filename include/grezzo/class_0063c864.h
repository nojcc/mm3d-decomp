// The text element class (vtable address point 0x63C864, header at 0x63C85C; its fields by offset in z3Dlayout.h,
// TEXT_*). Slot 4 (0x612004) is the rectangle hit test of Unk63CF28 (include/grezzo/class_0063cf28.h), false while the
// word at +0x24 is 0. No assert string names it.
#ifndef MM3D_CLASS_0063C864_H
#define MM3D_CLASS_0063C864_H

#include "global.h"
#include "grezzo/class_0063cf28.h"

// The base at +0xC, a visitor of a message's elements (docs/message.md): its vtable for this class is at 0x63C8F8, 29
// slots. Slot 0 is this class's vfunc_18 (0x5FE4AC, a thunk). Only the first three slots are declared.
struct Unk63C8F8Visitor {
    virtual void vfunc_18();         // [0]
    virtual void Visitor_vfunc_04(); // [1]
    virtual void Visitor_vfunc_08(); // [2]
};

struct Unk63C864 : Unk63CC14Obj, Unk63C8F8Visitor {
    virtual ~Unk63C864();    // [0] 0x5FEEE0, [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x61206C
    // [4] 0x612004: whether (x, y) is inside rect, grown by margin on each side; false while unk_024 is 0
    virtual bool vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin);
    virtual void vfunc_14(); // [5] 0x611F44
    virtual void vfunc_18(); // [6] 0x5FE4B4
    virtual void vfunc_1C(); // [7] 0x5FE3A0
    virtual void vfunc_20(); // [8] 0
    virtual void vfunc_24(); // [9] 0
    virtual void vfunc_28(); // [10] 0
    virtual void vfunc_2C(); // [11] 0
    virtual void vfunc_30(); // [12] 0
    virtual void vfunc_34(); // [13] 0
    virtual void vfunc_38(); // [14] 0
    virtual void vfunc_3C(); // [15] 0
    virtual void vfunc_40(); // [16] 0
    virtual void vfunc_44(); // [17] 0
    virtual void vfunc_48(); // [18] 0
    virtual void vfunc_4C(); // [19] 0
    virtual void vfunc_50(); // [20] 0
    virtual void vfunc_54(); // [21] 0
    virtual void vfunc_58(); // [22] 0
    virtual void vfunc_5C(); // [23] 0
    virtual void vfunc_60(); // [24] 0
    virtual void vfunc_64(); // [25] 0
    virtual void vfunc_68(); // [26] 0
    virtual void vfunc_6C(); // [27] 0x5FE8B8
    virtual void vfunc_70(); // [28] 0x5FECEC
    virtual void vfunc_74(); // [29] 0x5FEC84
    // The visitor's slot 2, 0x6141D0: calls vfunc_1C. Which of this vtable's slots it fills is not known (--vfe left
    // them 0).
    virtual void Visitor_vfunc_08();

    /* 0x010 */ char unk_010[0x14];
    /* 0x024 */ void* unk_024;
};

extern "C" {
void FUN_005fedf0(Unk63C864* self);                               // 0x5FEDF0: its constructor
void FUN_005fdc60(Unk63C864* self, const void* data, void* heap); // 0x5FDC60: sets it up from its data
}

#endif
