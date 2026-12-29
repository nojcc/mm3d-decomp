/* armcc 5.04 b82 NON_MATCHING. */
/* Graph_FrameEnd (0x124EC0): ends the frame's command lists for one screen or both, waits for a frame when asked to or
 * while unk_005 is set, and lights the screens after the first frames. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063ba7c.h"

extern "C" {

#ifdef NON_MATCHING
// About 5 words off: the registers of the count.
void Graph_FrameEnd(Unk1D6F7C* self, u32 screens, s32 wait) {
    if (self->unk_004 == 0) {
        return;
    }
    self->vfunc_14();
    if (screens == 0x400 || screens == 0x410 || screens == 0x402) {
        self->vfunc_0C();
    }
    if (screens == 0x401 || screens == 0x402) {
        self->vfunc_10();
    }
    FUN_00131970(&self->unk_AC);
    FUN_00131d44(self);
    FUN_0014887c(screens);
    if (wait != 0 || self->unk_005 != 0) {
        do {
            FUN_00137634(screens);
        } while (self->unk_0D0 > D_006A39F8.unk_10);
    }
    self->unk_0CC += D_006A39F8.unk_10 - self->unk_0D0 + D_006A39F8.unk_1C;
    self->unk_0CC = CLAMP_MAX(self->unk_0CC, self->unk_0C8);
    if (self->unk_005 != 0) {
        if (--self->unk_005 == 0) {
            GSPGPU_SetLcdForceBlack_WithSession();
        }
    }
    Graph_RunBoundCmdlist(&self->unk_AC);
    self->vfunc_18();
}
#endif
}
