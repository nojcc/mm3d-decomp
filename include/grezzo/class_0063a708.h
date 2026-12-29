// The class whose vtable address point is 0x63A708 (header at 0x63A700). No assert string names it. A screen part
// deriving from Unk63A054 (slot 9 draws, slot 11 says when it is done); it keeps Unk63A054's slot 10 (0x59E04C). Its
// destructor (0x5BE658) resets the vtable of the object at +4 (vtable 0x63CD68) and calls that object's 0x602EA8.
#ifndef MM3D_CLASS_0063A708_H
#define MM3D_CLASS_0063A708_H

#include "global.h"
#include "grezzo/class_0063a054.h"
#include "grezzo/class_0063c114.h"

extern "C" {
void func_00179AE8(void* obj, s32 lane, const Color_RGBAf* color, s32 order); // 0x17998C; fills a lane with color
}

// The object at vtable 0x63CD68, as far as Unk63A708 uses it. Its slots are not known.
struct Unk63CD68 {
    Unk63CD68(); // 0x603030
    virtual ~Unk63CD68();

    void FUN_00602800(); // Unk63A708 calls it when it builds, after FUN_00602890
    void FUN_00602890(PlayState* play);
    void FUN_00602a80();         // Unk63A708 calls it when it draws
    void FUN_00602ac0(f32 step); // Unk63A708 calls it when it updates
    void FUN_00602ea8();         // Unk63A708 calls it when it closes, and its destructor does too

    /* 0x04 */ PlayState* play;
    /* 0x08 */ struct UiDialogLayout* unk_08; // FUN_00602ea8 gives it back to the layout manager
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ char unk_0D[0x3];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ char unk_15[0x3];
    /* 0x18 */ Unk63C114Item* unk_18; // on the heap; FUN_00602ea8 takes it off Unk63C114's list and frees it
};

struct Unk63A708 : Unk63A054 {
    virtual ~Unk63A708();                            // [0] 0x5BE658; [1] (deleting) is 0
    virtual void vfunc_08();                         // [2] 0x5BE3A8
    virtual void vfunc_0C();                         // [3] 0
    virtual void vfunc_10();                         // [4] 0x5BE654
    virtual void vfunc_14();                         // [5] 0
    virtual int vfunc_18(UiScreenContext* context);  // [6] 0x5BE570
    virtual void Init(UiScreenContext* context);     // [7] 0x5BE468
    virtual void Update(UiScreenContext* context);   // [8] 0x5BE578
    virtual void DrawCursor();                       // [9] 0x5BE3AC
    virtual int vfunc_2C(UiScreenContext* context);  // [11] 0x5BE460
    virtual void vfunc_30(UiScreenContext* context); // [12] 0x5BE410

    /* 0x04 */ Unk63CD68 unk_04;
    /* 0x20 */ UiLayout* unk_20; // queue 4; vfunc_30 clears it
};

#endif
