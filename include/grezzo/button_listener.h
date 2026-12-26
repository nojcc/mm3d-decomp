// What a screen gives its buttons on the touch screen (UiStateLayout) to call when they are touched. The screens derive
// from it after their own base, so the game's copies of its methods take a pointer into the screen. Each returns
// whether it used the touch. No assert string names it, so the name is a placeholder.
#ifndef MM3D_BUTTON_LISTENER_H
#define MM3D_BUTTON_LISTENER_H

#include "grezzo/class_0063a054.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/unk_00729000.h"

struct UiButtonListener {
    // The touch starts on button.
    virtual bool vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context);
    // The touch moves over button.
    virtual bool vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context);
    // The touch leaves button, or ends on it.
    virtual bool OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context);
};

// D_00656010, the button that is held.
static inline UiStateLayout* GetHeldButton(void) {
    return (UiStateLayout*)D_00656010;
}

#endif
