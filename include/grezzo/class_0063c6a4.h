// The class whose vtable address point is 0x63C6A4 (header at 0x63C69C). No assert string names it.
// It derives from the class at 0x63C814. Its slot 10 is PlayActionIcon_Update (docs/hud.md), the A button.
#ifndef MM3D_CLASS_0063C6A4_H
#define MM3D_CLASS_0063C6A4_H

#include "grezzo/class_0063c814.h"

struct Unk63C6A4 : Unk63C814 {
    Unk63C6A4();                            // 0x5FA500
    virtual ~Unk63C6A4();                   // [0] 0x5FA544, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);         // [2] 0x5F9E54
    virtual void vfunc_0C();                // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg);       // [7] 0x5FA3F0
    virtual void vfunc_28(PlayState* play); // [10] 0x5F9E74 (PlayActionIcon_Update)

    /* 0x170 */ UiWidget* widgets[3];
    /* 0x17C */ UiAnim* textAnims[2];
    /* 0x184 */ UiAnimPlayer* players[3];
    /* 0x190 */ u16 unk_190;
    /* 0x192 */ u8 unk_192;
};

#endif
