// The class whose vtable address point is 0x63C814 (header at 0x63C80C). No assert string names it. It derives from
// the class at 0x63AB30 and is the base of the classes at 0x63C138 to 0x63C288: their destructors end by calling
// its destructor (0x5FD894), and their slot 7 calls its slot 7 (0x5FD750) first. The destructor is not defined
// here, so no file emits its vtable.
#ifndef MM3D_CLASS_0063C814_H
#define MM3D_CLASS_0063C814_H

#include "grezzo/class_0063ab30.h"

struct Unk63C814 : Unk63AB30 {
    Unk63C814();                    // 0x5FD870
    virtual ~Unk63C814();           // [0] 0x5FD894, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v); // [2] 0x5FD538
    virtual void vfunc_0C();        // [3] 0x5FD858
    virtual bool vfunc_14(f32 step, f32 x, f32 y, bool pressed, bool held, bool arg5, UiScreenContext* context,
                          bool arg7); // [5] 0x5FD558
    virtual void vfunc_18();          // [6] 0x5FD594
    virtual void vfunc_1C(void* arg); // [7] 0x5FD750
    virtual void vfunc_20();          // [8] 0x5FD590
    virtual void vfunc_24(void* arg); // [9] 0x5FD7FC

    /* 0x16C */ u32 unk_16C;
}; // size = 0x170

// A layout of its kind that shows a state (a button up or pressed, a tab chosen). Which class it is isn't known.
struct UiStateLayout : Unk63C814 {
    virtual void SetState(s32 state); // [10]

    /* 0x170 */ char unk_170[0x14];
    /* 0x184 */ struct UiButtonListener* listener; // the screen that has it
    /* 0x188 */ char unk_188[0x4];
    /* 0x18C */ u8 state; // a button's touch does nothing while it is 3
};

static inline f32 TouchInput_X(const TouchInput* touch) {
    s32 x = touch->status.x;

    return x;
}

static inline f32 TouchInput_Y(const TouchInput* touch) {
    s32 y = touch->status.y;

    return y;
}

// Steps a layout with the touch screen (slot 5).
static inline void UiLayout_StepTouch(UiLayout* layout, UiScreenContext* context, const TouchInput* touch, f32 step) {
    ((Unk63C814*)layout)
        ->vfunc_14(step, TouchInput_X(touch), TouchInput_Y(touch), TouchInput_GetPressed(touch) != 0,
                   TouchInput_GetHeld(touch) != 0, true, context, true);
}

extern "C" {
void* UiLayout_FindWidget(void* layout, const char* name); // 0x13BE50
void FUN_00191df4(UiWidgetPlace* place, f32 alpha);        // 0x191DF4: UiWidgetPlace_SetAlpha
void FUN_00611c90(void* layout, const char** names, void** widgets, s32 count,
                  s32 arg4);     // 0x611C90: the same as FUN_00159864, by a widget's own name or layout
void FUN_0019294c(void* player); // 0x19294C
void UiWidget_SetLayout(void* widget, void* layout);                            // 0x15120C
void FUN_00159864(void* layout, const char** names, void** widgets, s32 count); // 0x159864
void* FUN_001598a0(void* layout, const char* name, s32 flag);                   // 0x1598A0
}

#endif
