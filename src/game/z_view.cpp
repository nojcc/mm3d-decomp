/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_view.c.
 * View_ClearDistortion. The orientation is cleared and the scale and speed are set to 1.
 * FUN_00173968 is mm's View_SetPerspective without its flags.
 * FUN_0018a71c has the body of mm's View_SetDistortionSpeed. */
#include "global.h"

extern "C" {

s32 View_ClearDistortion(View* view) {
    view->distortionOrientation.x = 0.0f;
    view->distortionOrientation.y = 0.0f;
    view->distortionOrientation.z = 0.0f;
    view->distortionScale.x = 1.0f;
    view->distortionScale.y = 1.0f;
    view->distortionScale.z = 1.0f;
    view->distortionSpeed = 1.0f;
    return 1;
}

void FUN_00173968(View* view, f32 fovy, f32 zNear, f32 zFar) {
    view->fovy = fovy;
    view->zNear = zNear;
    view->zFar = zFar;
}

s32 FUN_0018a71c(View* view, f32 speed) {
    view->distortionSpeed = speed;
    return 1;
}
}
