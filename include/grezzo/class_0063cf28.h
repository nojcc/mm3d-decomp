// The class whose vtable address point is 0x63CF28 (header at 0x63CF20): slot 0 is 0x603B9C, slot 3 0x612690, slot 4
// (0x612634) a hit test of a point against a rectangle, slot 5 0x612580. No assert string names it.
#ifndef MM3D_CLASS_0063CF28_H
#define MM3D_CLASS_0063CF28_H

#include "global.h"
#include "grezzo/class_0063cc14.h"

struct Unk63CF28Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct Unk63CF28Data {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ Vec2f size;
};

struct Unk63CF28 : Unk63CC14Obj {
    Unk63CF28() {
        pos.z = 0.0f;
        pos.y = 0.0f;
        pos.x = 0.0f;
        size.z = 0.0f;
        size.x = 0.0f;
    }
    virtual ~Unk63CF28();    // [0] 0x603B9C, [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0x612690
    // [4] 0x612634: whether (x, y) is inside rect, grown by margin on each side
    virtual bool vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin);

    void Set(const Unk63CF28Data* data) {
        pos = data->pos;
        size = data->size;
    }

    /* 0x0C */ Vec3f pos;
    /* 0x18 */ Vec2f size; // z is the height
}; // size = 0x20

#endif
