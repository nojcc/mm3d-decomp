// The class whose vtable address point is 0x63C974 (header at 0x63C96C). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C974_H
#define MM3D_CLASS_0063C974_H

#include "grezzo/class_0063c814.h"

// What UiLayout_FindWidget returns for the two telop text panes; slot 7 keeps the word at +0x28.
struct Unk63C974Pane {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ void* unk_28;
};

struct Unk63C974 : Unk63C814 {
    virtual ~Unk63C974();           // [0] 0x5FF114, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5FEF8C
    virtual void vfunc_0C();        // [3] 0x5FF110
    virtual void vfunc_10(void* a, void* b, void* c, f32 speed, f32 extra); // [4] 0x5FF070
    virtual void vfunc_1C();                                                // [7] 0x5FEFE4

    /* 0x170 */ void* player;
    /* 0x174 */ void* anims[4];
    /* 0x184 */ void* texts[2];
    /* 0x18C */ u8 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 unk_194;
};

extern "C" {
extern const char* D_00656480[]; // "mapTelop_display", "mapTelop_vanish", "timeTelop_display", "timeTelop_vanish"
extern const char* D_00656490[]; // "e_map_telop_text", "e_time_telop_text"
}

#endif
