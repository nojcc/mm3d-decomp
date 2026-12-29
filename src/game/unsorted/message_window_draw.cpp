/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00196adc (0x196ADC): draws the message window, a layout, with an identity matrix, white and an identity texture
 * matrix. Written from the game's code. The draw is the window's slot at +0x10; it is called through Unk63AB30, whose
 * slot there takes the same arguments, and how the two classes are related is not known. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063ab30.h"

extern "C" {

#ifdef NON_MATCHING
// About 17 words off: the game sets up the matrices and the colour in another order.
void FUN_00196adc(MessageWindow* window, s32 arg1, f32 step) {
    Mtx34 mtx(Mtx34::Identity());
    Matrix2x3 texMtx = Matrix2x3::Identity();
    Color_RGBAf color = D_0061FA00;

    ((Unk63AB30*)window)->vfunc_10(&mtx, &color, &texMtx, step, 7);
}
#endif
}
