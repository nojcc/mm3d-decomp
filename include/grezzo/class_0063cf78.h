// The class whose vtable address point is 0x63CF78 (header at 0x63CF70): a widget's point element. No assert string
// names it.
#ifndef MM3D_CLASS_0063CF78_H
#define MM3D_CLASS_0063CF78_H

#include "global.h"
#include "grezzo/class_0063cc14.h"

struct Unk63CF78Data {
    /* 0x0 */ Vec3f pos;
};

struct Unk63CF78 : Unk63CC14Obj {
    Unk63CF78() {
        pos.z = 0.0f;
        pos.y = 0.0f;
        pos.x = 0.0f;
    }
    virtual ~Unk63CF78();

    void Set(const Unk63CF78Data* data) {
        pos = data->pos;
    }

    /* 0x0C */ Vec3f pos;
}; // size = 0x18

#endif
