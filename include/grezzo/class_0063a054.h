// The class whose vtable address point is 0x63A054 (header at 0x63A04C). No assert string names it. It has the first
// 13 slots of the screens' base (Unk63A0DC), every one of them empty or returning true except slot 10, and the screen
// parts at 0x63A2F0, 0x63A350, 0x63A3DC and 0x63A708 keep its slot 10.
#ifndef MM3D_CLASS_0063A054_H
#define MM3D_CLASS_0063A054_H

#include "global.h"
#include "grezzo/class_0063a0dc.h" // D_00656010

struct Unk63A054 {
    virtual ~Unk63A054();                            // [0] 0x5A0848; [1] (deleting) is 0
    virtual void vfunc_08();                         // [2] 0x5A0820
    virtual void vfunc_0C();                         // [3] 0
    virtual void vfunc_10();                         // [4] 0x5A0844
    virtual void vfunc_14();                         // [5] 0
    virtual int vfunc_18(UiScreenContext* context);  // [6] 0x5A0838
    virtual void Init(UiScreenContext* context);     // [7] 0x5A0834
    virtual void Update(UiScreenContext* context);   // [8] 0x5A0840
    virtual void DrawCursor();                       // [9] 0x5A0824
    virtual void vfunc_28(UiScreenContext* context); // [10] 0x59E04C
    virtual int vfunc_2C(UiScreenContext* context);  // [11] 0x5A082C
    virtual void vfunc_30(UiScreenContext* context); // [12] 0x5A0828
};

#endif
