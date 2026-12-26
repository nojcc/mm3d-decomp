// The class whose vtable address point is 0x63A8AC (header at 0x63A8A4). No assert string names it. A screen
// deriving from Unk63A0DC (its destructor, 0x5C2B3C, tail-calls the base's); its build, slot 10 and slot 12 call
// the base's and then, in play, set play state fields, and its slots 2, 4, 6, 8, 9 and 11 only call the base's.
#ifndef MM3D_CLASS_0063A8AC_H
#define MM3D_CLASS_0063A8AC_H

#include "grezzo/class_0063a0dc.h"

struct Unk63A8AC : Unk63A0DC {
    virtual ~Unk63A8AC();                    // [0] 0x5C2B3C: a tail call to the base's
    void vfunc_08();                         // [2] 0x5C2A48
    void vfunc_10();                         // [4] 0x5C2AE4
    int vfunc_18(UiScreenContext* context);  // [6] 0x5C2AD8
    void Init(UiScreenContext* context);     // [7] 0x5C2A84
    void Update(UiScreenContext* context);   // [8] 0x5C2ADC
    void DrawCursor();                       // [9] 0x5A1B44: the base's (a tail call armlink made a NOP)
    void vfunc_28(UiScreenContext* context); // [10] 0x5C2AE8
    int vfunc_2C(UiScreenContext* context);  // [11] 0x5A1BA8: the base's (a tail call armlink made a NOP)
    void vfunc_30(UiScreenContext* context); // [12] 0x5C2A4C

    /* 0x20 */ char unk_20[0x4];
};

#endif
