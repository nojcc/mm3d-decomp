/* armcc 5.04 b82 matched TU. */
/* LayoutManagerUnk3C::FUN_00150e5c (0x150E5C): destroys the layouts that the widgets below this one stand for, then its
 * own, and passes the widget to slot 2 of the object at +0x10. FUN_001daaf8 calls it. Written from the game's code. */
#include "global.h"

struct Unk150E5CVisitor {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(UiWidget* widget);
};

struct Unk150E5C {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ Unk150E5CVisitor* unk_10;
};

void LayoutManagerUnk3C::FUN_00150e5c(UiWidget* widget) {
    for (s32 i = 0; i < (s32)widget->childCount; i++) {
        if (widget->children[i] != NULL) {
            FUN_00150e5c(widget->children[i]);
        }
    }
    if (widget->layout != NULL) {
        FUN_001daaf8(widget->layout);
    }
    if (widget->siblings != NULL) {
        ((Unk150E5C*)this)->unk_10->vfunc_08(widget);
    }
}
