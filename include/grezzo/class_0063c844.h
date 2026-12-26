// The class whose vtable address point is 0x63C844 (header at 0x63C83C): slot 0 is 0x5FD898, slot 3 0x611EB8, slot 4
// (0x611E78) a hit test of a point against a circle, slot 5 0x611E0C. No assert string names it.
#ifndef MM3D_CLASS_0063C844_H
#define MM3D_CLASS_0063C844_H

#include "global.h"
#include "grezzo/class_0063cc14.h"

struct Unk63C844Circle {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 radius;
};

struct Unk63C844Data {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ f32 radius;
};

struct Unk63C844 : Unk63CC14Obj {
    Unk63C844() {
        pos.z = 0.0f;
        pos.y = 0.0f;
        pos.x = 0.0f;
        radius = 0.0f;
    }
    virtual ~Unk63C844();    // [0] 0x5FD898, [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x611EB8
    // [4] 0x611E78: whether (x, y) is inside circle, its radius grown by 1 when grow is set
    virtual bool vfunc_10(f32 x, f32 y, const Unk63C844Circle* circle, bool grow);

    // The radius goes through a core register, as a block copy does.
    void Set(const Unk63C844Data* data) {
        pos = data->pos;
        memcpy(&radius, &data->radius, sizeof(radius));
    }

    /* 0x0C */ Vec3f pos;
    /* 0x18 */ f32 radius;
}; // size = 0x1C

#endif
