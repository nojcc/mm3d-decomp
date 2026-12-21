/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c: func_800B72F8 (0x23E314), with its two statements in the other order in MM3D (pushForce is added
 * to before yRotation is stored). Its own unit, at its own place in the game's code. */
#include "global.h"

extern "C" void func_800B72F8(DynaPolyActor* dyna, f32 extraPushForce, s16 yRotation) {
    dyna->pushForce += extraPushForce;
    dyna->yRotation = yRotation;
}
