/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_play.c.
 * Play_Main. `this` is `self`. MM3D's: FUN_00167c8c and FUN_0015e914 come first (0x14F564), the first call waits for
 * the objects (0x14F56C to 0x14F5C0), unk_15C and unk_15E of unk_0100 are set before Play_Draw (0x14F5DC to 0x14F6A8),
 * and the calls after it are others. */
#include "global.h"
#include "z3Dui.h"
#include "grezzo/class_0063a748.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off: the game sets 0 before 0x4000 (0x14F6A0). 1 off with the test negated, whose only reason is the
// generated code, so it is ruled out.
void Play_Main(GameState* thisx) {
    PlayState* self = (PlayState*)thisx;

    FUN_00167c8c(&self->unk_CB1C);
    FUN_0015e914();

    if (!self->unk_0A7C) {
        while (!FUN_00177a40(&self->objectCtx)) {
            FUN_001758a4(&self->objectCtx);
            FUN_0014e9d4();
            svcSleepThread(0);
        }
        if (FUN_0016092c(self)) {
            while (!FUN_00160ab4(&self->objectCtx)) {
                FUN_001758a4(&self->objectCtx);
                FUN_0014e9d4();
                svcSleepThread(0);
            }
        }
        self->unk_0A7C = true;
    }

    Play_Update(self);

    {
        Input input = *CONTROLLER1(&self->state);
        PlayUnk100* unk = self->unk_0100;

        unk->unk_15C = FUN_00176460(self);
        if (UiScreenMgr::IsSame(UiScreenContext_Get()->activeScreen, UiScreenMgr::Get().GetScreen(UI_SCREEN_BLACK))) {
            unk->unk_15E = 0x4000;
        } else {
            unk->unk_15E = 0;
        }
        Play_Draw(self);
        *CONTROLLER1(&self->state) = input;
    }

    FUN_0015dbd4(self);
    FUN_0015e8c8();
    FUN_00169bcc(&self->roomNum, &self->objectCtx);
}
#endif
}
